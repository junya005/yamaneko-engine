// Copyright 2026 Junya005
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

/// @file PhysicsWorld3D.cpp
/// 3Dコリジョンワールドを管理するクラスの実装。

#include <Jolt/Jolt.h>
#include <Jolt/Physics/PhysicsSystem.h>
#include <Jolt/Physics/PhysicsSettings.h>
#include <Jolt/Physics/Body/BodyCreationSettings.h>
#include <Jolt/Physics/Body/BodyActivationListener.h>
#include <Jolt/Physics/Collision/Shape/BoxShape.h>
#include <Jolt/Physics/Collision/Shape/SphereShape.h>
#include <Jolt/Physics/Collision/Shape/CapsuleShape.h>
#include <Jolt/Physics/Collision/RayCast.h>
#include <Jolt/Physics/Collision/CastResult.h>
#include <Jolt/Physics/Collision/ContactListener.h>

#include "yamaneko/core/physics/PhysicsWorld3D.h"
#include "physics/backend/JoltBackend.h"
#include "yamaneko/core/debug/Log.h"

#include <mutex>
#include <type_traits>

namespace yamaneko_engine {
    namespace {
        // --- 型変換ヘルパー ---
        JPH::RVec3 ToJoltVec3(const Vector3& v) { 
            return JPH::RVec3(v.x, v.y, v.z);
        }

        Vector3 FromJoltVec3(const JPH::RVec3& v) {
            return Vector3(static_cast<float>(v.GetX()), static_cast<float>(v.GetY()), static_cast<float>(v.GetZ()));
        }

        JPH::Quat ToJoltQuat(const Quaternion& q) { 
            return JPH::Quat(q.x, q.y, q.z, q.w).Normalized(); 
        }
       
        Quaternion FromJoltQuat(const JPH::Quat& q) { 
            return Quaternion(q.GetW(), q.GetX(), q.GetY(), q.GetZ()); 
        }

        JPH::BodyID ToBodyID(PhysicsBodyHandle h) {
            return h.IsValid() ? JPH::BodyID(static_cast<uint32_t>(h.value)) : JPH::BodyID();
        }

        PhysicsBodyHandle FromBodyID(JPH::BodyID id) {
            return id.IsInvalid() ? PhysicsBodyHandle{} : PhysicsBodyHandle{ static_cast<uint64_t>(id.GetIndexAndSequenceNumber()) };
        }

        JPH::EMotionType ToMotionType(PhysicsBodyType type) {
            switch (type) {
            case PhysicsBodyType::kStatic:    return JPH::EMotionType::Static;
            case PhysicsBodyType::kKinematic: return JPH::EMotionType::Kinematic;
            case PhysicsBodyType::kDynamic:   return JPH::EMotionType::Dynamic;
            }
            return JPH::EMotionType::Dynamic;
        }

        namespace Layers {
            static constexpr JPH::ObjectLayer NON_MOVING = 0;
            static constexpr JPH::ObjectLayer MOVING = 1;
            static constexpr JPH::ObjectLayer NUM_LAYERS = 2;
        }

        namespace BroadPhaseLayers {
            static constexpr JPH::BroadPhaseLayer NON_MOVING(0);
            static constexpr JPH::BroadPhaseLayer MOVING(1);
            static constexpr JPH::uint NUM_LAYERS = 2;
        }

        class ObjectLayerPairFilterImpl final : public JPH::ObjectLayerPairFilter {
        public:
            bool ShouldCollide(JPH::ObjectLayer a, JPH::ObjectLayer b) const override {
                return a == Layers::NON_MOVING ? (b == Layers::MOVING) : true;
            }
        };

        class BPLayerInterfaceImpl final : public JPH::BroadPhaseLayerInterface {
        public:
            JPH::uint GetNumBroadPhaseLayers() const override { return BroadPhaseLayers::NUM_LAYERS; }

            JPH::BroadPhaseLayer GetBroadPhaseLayer(JPH::ObjectLayer layer) const override {
                return layer == Layers::NON_MOVING ? BroadPhaseLayers::NON_MOVING : BroadPhaseLayers::MOVING;
            }

#if defined(JPH_EXTERNAL_PROFILE) || defined(JPH_PROFILE_ENABLED)
            const char* GetBroadPhaseLayerName(JPH::BroadPhaseLayer layer) const override {
                return layer == BroadPhaseLayers::NON_MOVING ? "NON_MOVING" : "MOVING";
            }
#endif
        };

        class ObjectVsBroadPhaseLayerFilterImpl final : public JPH::ObjectVsBroadPhaseLayerFilter {
        public:
            bool ShouldCollide(JPH::ObjectLayer layer, JPH::BroadPhaseLayer bp) const override {
                return layer == Layers::NON_MOVING ? (bp == BroadPhaseLayers::MOVING) : true;
            }
        };

        class ContactListenerImpl final : public JPH::ContactListener {
        public:
            void OnContactAdded(const JPH::Body& b1, const JPH::Body& b2, const JPH::ContactManifold& manifold, JPH::ContactSettings&) override {
                PushEvent(ContactEventType::kEnter, b1, b2, manifold);
            }

            void OnContactPersisted(const JPH::Body& b1, const JPH::Body& b2, const JPH::ContactManifold& manifold, JPH::ContactSettings&) override {
                PushEvent(ContactEventType::kStay, b1, b2, manifold);
            }

            void OnContactRemoved(const JPH::SubShapeIDPair& pair) override {
                ContactEvent3D ev{};
                ev.type = ContactEventType::kExit;
                ev.body_a = FromBodyID(pair.GetBody1ID());
                ev.body_b = FromBodyID(pair.GetBody2ID());
                std::lock_guard<std::mutex> lock(mutex_);
                events_.push_back(ev);
            }

            std::vector<ContactEvent3D> Drain() {
                std::lock_guard<std::mutex> lock(mutex_);
                std::vector<ContactEvent3D> out;
                out.swap(events_);
                return out;
            }

        private:
            void PushEvent(ContactEventType type, const JPH::Body& b1, const JPH::Body& b2, const JPH::ContactManifold& manifold) {
                ContactEvent3D ev{};
                ev.type = type;
                ev.body_a = FromBodyID(b1.GetID());
                ev.body_b = FromBodyID(b2.GetID());
                ev.user_data_a = b1.GetUserData();
                ev.user_data_b = b2.GetUserData();
                ev.normal = FromJoltVec3(JPH::RVec3(manifold.mWorldSpaceNormal));

                if (!manifold.mRelativeContactPointsOn1.empty()) {
                    ev.contact_point = FromJoltVec3(manifold.GetWorldSpaceContactPointOn1(0));
                }

                std::lock_guard<std::mutex> lock(mutex_);
                events_.push_back(ev);
            }

            std::mutex mutex_;
            std::vector<ContactEvent3D> events_;
        };

        JPH::ShapeRefC CreateJoltShape(const PhysicsShape3D& desc) {
            auto create_shape_lamda = [](const auto& s) -> JPH::ShapeRefC {
                using T = std::decay_t<decltype(s)>;
                if constexpr (std::is_same_v<T, BoxShape3D>) {
                    return new JPH::BoxShape(JPH::Vec3(s.size.x * 0.5f, s.size.y * 0.5f, s.size.z * 0.5f));
                }
                else if constexpr (std::is_same_v<T, SphereShape3D>) {
                    return new JPH::SphereShape(s.radius);
                }
                else if constexpr (std::is_same_v<T, CapsuleShape3D>) {
                    return new JPH::CapsuleShape(s.height * 0.5f, s.radius);
                }
			};

            return std::visit(create_shape_lamda, desc);
        }
    }

    /* namespace yamaneko_engine */

    struct PhysicsWorld3D::Impl {
        BPLayerInterfaceImpl bp_layer_interface;
        ObjectVsBroadPhaseLayerFilterImpl obj_vs_bp_filter;
        ObjectLayerPairFilterImpl obj_layer_pair_filter;
        ContactListenerImpl contact_listener;
        JPH::PhysicsSystem physics_system;
    };

    PhysicsWorld3D::PhysicsWorld3D(const Config::PhysicsConfig& config)
        : impl_(std::make_unique<Impl>()) {
        constexpr JPH::uint cNumBodyMutexes = 0;

        impl_->physics_system.Init(
            config.max_bodies,
            cNumBodyMutexes,
            config.max_body_pairs,
            config.max_contact_constraints,
            impl_->bp_layer_interface,
            impl_->obj_vs_bp_filter,
            impl_->obj_layer_pair_filter
        );

        impl_->physics_system.SetContactListener(&impl_->contact_listener);
        impl_->physics_system.SetGravity(JPH::Vec3(config.gravity.x, config.gravity.y, config.gravity.z));
    }

    PhysicsWorld3D::~PhysicsWorld3D() {
        Clear();
    }

    void PhysicsWorld3D::Step(float fixed_delta_time) {
        if (fixed_delta_time <= 0.0f) return;

        constexpr int cCollisionSteps = 1;

        impl_->physics_system.Update(
            fixed_delta_time,
            cCollisionSteps,
            jolt_backend::GetTempAllocator(),
            jolt_backend::GetJobSystem()
        );
    }

    void PhysicsWorld3D::Clear() {
        JPH::BodyIDVector body_ids;
        impl_->physics_system.GetBodies(body_ids);

        if (!body_ids.empty()) {
            auto& bi = impl_->physics_system.GetBodyInterface();
            bi.RemoveBodies(body_ids.data(), static_cast<int>(body_ids.size()));
            bi.DestroyBodies(body_ids.data(), static_cast<int>(body_ids.size()));
        }

        impl_->contact_listener.Drain();
    }

    PhysicsBodyHandle PhysicsWorld3D::CreateBody(const PhysicsBody3D& desc) {
        JPH::ShapeRefC shape = CreateJoltShape(desc.shape);
        const JPH::ObjectLayer layer = (desc.type == PhysicsBodyType::kStatic) ? Layers::NON_MOVING : Layers::MOVING;

        JPH::BodyCreationSettings settings(shape, ToJoltVec3(desc.position), ToJoltQuat(desc.rotation), ToMotionType(desc.type), layer);
        settings.mFriction = desc.friction;
        settings.mRestitution = desc.restitution;
        settings.mLinearDamping = desc.linear_damping;
        settings.mAngularDamping = desc.angular_damping;
        settings.mGravityFactor = desc.gravity_scale;
        settings.mIsSensor = desc.is_trigger;
        settings.mUserData = desc.user_data;

        if (desc.type == PhysicsBodyType::kDynamic && desc.mass > 0.0f) {
            settings.mOverrideMassProperties = JPH::EOverrideMassProperties::CalculateInertia;
            settings.mMassPropertiesOverride.mMass = desc.mass;
        }

        auto& bi = impl_->physics_system.GetBodyInterface();
        const JPH::EActivation activation = (desc.type == PhysicsBodyType::kStatic) ? JPH::EActivation::DontActivate : JPH::EActivation::Activate;
        JPH::BodyID id = bi.CreateAndAddBody(settings, activation);
        return FromBodyID(id);
    }

    void PhysicsWorld3D::DestroyBody(PhysicsBodyHandle handle) {
        JPH::BodyID id = ToBodyID(handle);

        if (id.IsInvalid()) return;

        auto& bi = impl_->physics_system.GetBodyInterface();
        if (bi.IsAdded(id)) {
            bi.RemoveBody(id);
        }

        bi.DestroyBody(id);
    }

    RaycastHit3D PhysicsWorld3D::Raycast(const Vector3& origin, const Vector3& direction, float max_distance) const {
        const JPH::RRayCast ray(ToJoltVec3(origin), JPH::Vec3(direction.x, direction.y, direction.z) * max_distance);
        
        RaycastHit3D out{};
        JPH::RayCastResult hit;

        if (impl_->physics_system.GetNarrowPhaseQuery().CastRay(ray, hit)) {
            out.hit = true;
            out.body = FromBodyID(hit.mBodyID);
            out.fraction = hit.mFraction;
            out.point = FromJoltVec3(ray.GetPointOnRay(hit.mFraction));

            // user_data と法線は BodyLockRead で安全に取得
            JPH::BodyLockRead lock(impl_->physics_system.GetBodyLockInterface(), hit.mBodyID);
            if (lock.Succeeded()) {
                const JPH::Body& body = lock.GetBody();
                out.user_data = body.GetUserData();
                out.normal = FromJoltVec3(JPH::RVec3(body.GetWorldSpaceSurfaceNormal(hit.mSubShapeID2, ray.GetPointOnRay(hit.mFraction))));
            }
        }

        return out;
    }

    std::vector<ContactEvent3D> PhysicsWorld3D::DrainContactEvents() {
        return impl_->contact_listener.Drain();
    }

}
