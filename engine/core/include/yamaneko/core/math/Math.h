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

/// @file Math.h
/// glmのエイリアスと数学的関数のラッパー。

#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/quaternion.hpp>

namespace yamaneko_engine {
	using Vector2 = glm::vec2;
	using Vector3 = glm::vec3;
	using Vector4 = glm::vec4;
	using Vector2Int = glm::ivec2;
	using Matrix4 = glm::mat4;
	using Quaternion = glm::quat;

	namespace Math {
		constexpr float PI = 3.14159265358979323846f;

		inline float Sin(float angle) { return glm::sin(angle); }
		inline float Cos(float angle) { return glm::cos(angle); }
		inline float Tan(float angle) { return glm::tan(angle); }

		inline float Radians(float degrees) { return glm::radians(degrees); }

		inline Matrix4 Translate(const Matrix4& matrix, const Vector3& vector) { return glm::translate(matrix, vector); }
		inline Matrix4 Rotate(const Matrix4& matrix, float angle, const Vector3& axis) { return glm::rotate(matrix, angle, axis); }
		inline Matrix4 Scale(const Matrix4& matrix, const Vector3& scale) { return glm::scale(matrix, scale); }

		inline Matrix4 LookAt(Vector3 eye, Vector3 center, Vector3 up) { return glm::lookAt(eye, center, up); }
		inline Matrix4 Perspective(float fov, float aspect, float near, float far) { return glm::perspective(fov, aspect, near, far); }

		inline float Dot(Vector3 a, Vector3 b) { return glm::dot(a, b); }
		inline Vector3 Normalize(Vector3 v) { return glm::normalize(v); }
	}
}
