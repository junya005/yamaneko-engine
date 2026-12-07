/// <file>Collision.h</file>
/// <summary>
/// 衝突判定ロジックの定義。
/// </summary>
/// <remarks>
/// Copyright (c) 2026 junya005
///
/// This software is released under the MIT License.
/// https://github.com/junya005/yamaneko-engine
/// </remarks>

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