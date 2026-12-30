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

/// @file TransformSystem.h
/// ECSにおける、TransformComponentに関する一括操作を行うシステムの宣言。

#pragma once	
#include "yamaneko/core/ecs/World.h"

namespace yamaneko_engine {
	class TransformSystem {
	public:
		/// @brief ワールド内の変換行列を更新します。
		/// @param world 変換行列を更新する対象のワールドへの参照。
		static void UpdateTransformMatrices(World& world);
	};
}
