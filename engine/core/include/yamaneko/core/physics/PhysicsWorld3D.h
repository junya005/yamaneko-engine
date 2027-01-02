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

/// @file PhysicsWorld3D.h
/// 3Dコリジョンワールドを管理するクラスの定義。

#pragma once
#include <memory>
#include <vector>
#include "yamaneko/core/config/Config.h"
#include "yamaneko/core/physics/PhysicsTypes.h"

namespace yamaneko_engine {

    class PhysicsWorld3D {
    public:
        explicit PhysicsWorld3D(const Config::PhysicsConfig& config = Config::Get().physics);
        ~PhysicsWorld3D();

        PhysicsWorld3D(const PhysicsWorld3D&) = delete;
        PhysicsWorld3D& operator=(const PhysicsWorld3D&) = delete;

        void SetGravity(const Vector3& gravity);
        Vector3 GetGravity() const;

        void Step(float fixed_delta_time);
        void Clear();

        PhysicsBodyHandle CreateBody(const PhysicsBody3D& desc);
        void DestroyBody(PhysicsBodyHandle handle);
        bool IsBodyActive(PhysicsBodyHandle handle) const;

        void SetBodyTransform(PhysicsBodyHandle handle, const Vector3& position, const Quaternion& rotation, bool activate = true);
        bool GetBodyTransform(PhysicsBodyHandle handle, Vector3& out_position, Quaternion& out_rotation) const;

        void SetLinearVelocity(PhysicsBodyHandle handle, const Vector3& velocity);
        Vector3 GetLinearVelocity(PhysicsBodyHandle handle) const;
        void AddForce(PhysicsBodyHandle handle, const Vector3& force);
        void AddImpulse(PhysicsBodyHandle handle, const Vector3& impulse);

        RaycastHit3D Raycast(const Vector3& origin, const Vector3& direction, float max_distance) const;

        /// @brief Step 中に蓄積された衝突イベントをスレッドセーフに回収し、内部バッファをクリアする
        std::vector<ContactEvent3D> DrainContactEvents();

    private:
        struct Impl;
        std::unique_ptr<Impl> impl_;
    };
}
