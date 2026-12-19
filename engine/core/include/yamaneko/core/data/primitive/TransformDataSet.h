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

/// @file TransformDataSet.h
/// トランスフォームデータセットクラスの宣言。

#pragma once
#include "yamaneko/core/data/EntityDataSet.h"
#include "yamaneko/core/math/Math.h"
#include "yamaneko/core/math/Transform.h"

namespace yamaneko_engine 
{
	/// @brief エンティティのローカル変換情報とワールド変換行列を保持する構造体。
	struct TransformRecord {
		Transform local;
		Matrix4 world_matrix = Matrix4(1.0f);
	};

	// ボイラープレート削減のため、EntityDataSetをクラステンプレートとして使用しています。
	// 詳細は EntityDataSet.h を参照してください。
	/// @brief TransformRecord を管理するデータセットクラス
	using TransformDataSet = EntityDataSet<TransformRecord>;
}