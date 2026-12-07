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

/// @file Collision.h
/// 衝突判定ロジックの定義。

#pragma once

#include "yamaneko/core/math/Math.h"

namespace yamaneko_engine::Physics {
	struct PhysicsData {
		Vector3 position;
		float radius;
	};

	inline bool CheckSphereCollision(const PhysicsData& a, const PhysicsData& b) {
		Vector3 diff = b.position - a.position;

		float dist_sq = Math::Dot(diff, diff);
		float radius_sum = a.radius + b.radius;

		return dist_sq <= (radius_sum * radius_sum);
	}
}