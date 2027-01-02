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

/// @file PhysicsType.h
/// 物理システムで使用する型の定義。

#pragma once
#include <cstdint>
#include <variant>
#include "yamaneko/core/math/Math.h"

namespace yamaneko_engine {
	struct PhysicsWorldHandle {
		uint64_t value = 0;
		bool IsValid() const { return value != 0; }
		bool operator==(const PhysicsWorldHandle& other) const = default;
	};

	struct PhysicsBodyHandle {
		uint64_t value = 0;
		bool IsValid() const { return value != 0; }
		bool operator==(const PhysicsBodyHandle& other) const = default;
	};

	enum class PhysicsBodyType : uint8_t {
		kStatic,
		kDynamic,
		kKinematic
	};

	enum class ContactEventType : uint8_t {
		kEnter,
		kStay,
		kExit
	};

	/* 3D定義 */
	struct BoxShape3D { Vector3 size{ 1.0f, 1.0f, 1.0f }; };
	struct SphereShape3D { float radius = 0.5f; };
	struct CapsuleShape3D { float height{ 1.0f }; float radius = 0.5f; };
	using PhysicsShape3D = std::variant<BoxShape3D, SphereShape3D, CapsuleShape3D>;

	struct PhysicsBody3D {
		PhysicsBodyType type = PhysicsBodyType::kDynamic;
		Vector3 position{ 0.0f, 0.0f, 0.0f };
		Quaternion rotation{ 1.0f, 0.0f, 0.0f, 0.0f };
		PhysicsShape3D shape = BoxShape3D{};
		float mass = 1.0f;
		float friction = 0.5f;
		float restitution = 0.5f;
		float linear_damping = 0.01f;
		float angular_damping = 0.01f;
		float gravity_scale = 1.0f;
		bool is_trigger = false;
		uint16_t layer = 0xFFFF;
		uint64_t user_data = 0;
	};

	struct ContactEvent3D {
		ContactEventType type;
		PhysicsBodyHandle body_a;
		PhysicsBodyHandle body_b;
		uint64_t user_data_a;
		uint64_t user_data_b;
		Vector3 normal{ 0.0f, 1.0f, 0.0f };
		Vector3 contact_point{ 0.0f, 0.0f, 0.0f };
	};

	struct RaycastHit3D {
		bool hit = false;
		PhysicsBodyHandle body;
		Vector3 point{ 0.0f, 0.0f, 0.0f };
		Vector3 normal{ 0.0f, 1.0f, 0.0f };
		float distance = 0.0f;
		uint64_t user_data = 0;
		float fraction = 0.0f;
	};

	/* 2D定義 */
	struct BoxShape2D { Vector2 size{ 1.0f, 1.0f }; };
	struct CircleShape2D { float radius = 0.5f; };
	using PhysicsShape2D = std::variant<BoxShape2D, CircleShape2D>;

	struct PhysicsBody2D {
		PhysicsBodyType type = PhysicsBodyType::kDynamic;
		Vector2 position{ 0.0f, 0.0f };
		float rotation_radians = 0.0f;
		PhysicsShape2D shape = BoxShape2D{};
		float density = 1.0f;
		float friction = 0.5f;
		float restitution = 0.5f;
		float gravity_scale = 1.0f;
		bool is_trigger = false;
		bool fixed_rotation = false;
		uint16_t layer = 0xFFFF;
		uint64_t user_data = 0;
	};

	struct ContactEvent2D {
		ContactEventType type = ContactEventType::kEnter;
		PhysicsBodyHandle body_a;
		PhysicsBodyHandle body_b;
		Vector2 normal{ 0.0f, 1.0f };
		Vector2 contact_point{ 0.0f, 0.0f };
	};
}
