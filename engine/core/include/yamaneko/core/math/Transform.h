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

/// @file Transform.h
/// 空間上における情報を表す構造体の定義。

#pragma once

#include "yamaneko/core/math/Math.h"

namespace yamaneko_engine {
	struct Transform {
	public:
		Vector3 position;
		Vector3 rotation; // ラジアン単位
		Vector3 scale;
		Transform() : position(0.0f, 0.0f, 0.0f), rotation(0.0f, 0.0f, 0.0f), scale(1.0f, 1.0f, 1.0f) {}

		Matrix4 GetRotationMatrix() const {
			Matrix4 rot = Matrix4(1.0f);
			rot = Math::Rotate(rot, rotation.x, Vector3(1.0f, 0.0f, 0.0f));
			rot = Math::Rotate(rot, rotation.y, Vector3(0.0f, 1.0f, 0.0f));
			rot = Math::Rotate(rot, rotation.z, Vector3(0.0f, 0.0f, 1.0f));
			return rot;
		}

		Vector3 GetForwardVector() const {
			return Vector3(GetRotationMatrix() * Vector4(0.0f, 0.0f, -1.0f, 0.0f));
		}

		Vector3 GetUpVector() const {
			return Vector3(GetRotationMatrix() * Vector4(0.0f, 1.0f, 0.0f, 0.0f));
		}

		Vector3 GetRightVector() const {
			return Vector3(GetRotationMatrix() * Vector4(1.0f, 0.0f, 0.0f, 0.0f));
		}

		Matrix4 GetModelMatrix() const {
			Matrix4 model = Matrix4(1.0f);
			model = Math::Translate(model, position);
			model = model * GetRotationMatrix();
			model = Math::Scale(model, scale);
			return model;
		}
	};
}
