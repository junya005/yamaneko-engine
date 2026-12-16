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

/// @file DataSet.h
/// データセット基底クラスの宣言。

#pragma once
#include "yamaneko/core/UUID.h"

namespace yamaneko_engine {
	/// @brief 管理対象となるデータの基底クラス
	class DataSet {
	public:
		DataSet() = default;
		virtual ~DataSet() = default;

		/// @brief オブジェクトの内容をクリアする純粋仮想関数です。
		virtual void Clear() = 0;

		/// @brief エンティティが破棄されたときに呼び出される純粋仮想関数です。
		/// @param entity_id 破棄されたエンティティのID。
		/// @note この関数は、DataRepositoryから呼び出されることを想定しています。
		virtual void OnEntityDestroyed(const UUID& entity_id) = 0;
	};
}