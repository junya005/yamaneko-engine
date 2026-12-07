/// <file>Vertex.h</file>
/// <summary>
/// 頂点に関する構造体の定義。
/// </summary>
/// <remarks>
/// Copyright (c) 2026 junya005
///
/// This software is released under the MIT License.
/// https://github.com/junya005/yamaneko-engine
/// </remarks>

#pragma once

#include "yamaneko/core/math/Math.h"

using namespace yamaneko_engine;

namespace yamaneko_engine::director {
	struct Vertex {
		Vector3 position;
		Vector3 normal;
		Vector2 tex_coords;
	};
}
