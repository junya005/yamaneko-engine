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

/// @file EntityRegistry.h
/// エンティティレジストリクラスの宣言。

#pragma once
#include "yamaneko/core/UUID.h"
#include <string>
#include <vector>
#include <unordered_map>

namespace yamaneko_engine {
	/// @brief エンティティの情報を保持する構造体
	struct EntityRecord{
		UUID id;
		std::string name;
		std::string tag;
		bool is_active;
		UUID parent_id = UUID::GetNil();
		std::vector<UUID> children_ids;
	};

	/// @brief エンティティの管理（作成・保持・検索・削除）を行うクラス
	class EntityRegistry {
	public:
		EntityRegistry() = default;
		~EntityRegistry() = default;
		
		// コピーコンストラクタとコピー代入演算子を削除して、インスタンスのコピーを禁止します。
		EntityRegistry(const EntityRegistry&) = delete;
		EntityRegistry& operator=(const EntityRegistry&) = delete;

		/// @brief 指定した名前とタグを使用して EntityRecord を作成します。
		/// @param name 作成するエンティティの名前です。
		/// @param tag 作成するエンティティに関連付けるタグです。
		/// @return 作成された EntityRecord への参照を返します。
		EntityRecord& Create(const std::string& name, const std::string& tag);

		/// @brief UUID の配列を返し、破棄された対象を示します。
		/// @param entity_id 破棄するエンティティの UUID です。
		/// @return 破棄された対象の UUID を格納した `std::vector<UUID>`。
		std::vector<UUID> Destroy(const UUID& entity_id);

		/// @brief 指定した子要素の親を新しい親要素に設定します。
		/// @param child_id 親を変更する子要素の UUID です。
		/// @param new_parent_id 新しく設定する親要素の UUID です。
		/// @return 親の設定に成功した場合は true、それ以外の場合は false を返します。
		bool SetParent(const UUID& child_id, const UUID& new_parent_id);
		
		/// @brief 指定した UUID のエンティティが存在するかを確認します。
		/// @param entity_id 確認するエンティティの UUID です。
		/// @return エンティティが存在する場合は true、それ以外の場合は false を返します。
		bool IsExist(const UUID& entity_id) const;

		/// @brief 指定されたエンティティがアクティブ状態かどうかを確認します。
		/// @param entity_id 状態を確認するエンティティのUUID。
		/// @return エンティティがアクティブであれば true、それ以外は false。
		bool IsActive(const UUID& entity_id) const;

		/// @brief 指定されたエンティティ ID に一致するレコードを検索します。
		/// @param entity_id 検索対象のエンティティを識別する UUID です。
		/// @return 一致するエンティティが見つかった場合はその `EntityRecord` への定数ポインタを返し、見つからない場合は `nullptr` を返します。
		const EntityRecord* Find(const UUID& entity_id) const;

		/// @brief すべてのエンティティ レコードを格納したマップを取得します。
		/// @return UUID をキー、EntityRecord を値とする `std::unordered_map` への const 参照を返します。
		const std::unordered_map<UUID, EntityRecord>& GetAll() const;

		/// @brief すべてのエンティティ レコードを格納したマップを取得します（変更可能）。
		/// @return UUID をキー、EntityRecord を値とする `std::unordered_map` への参照を返します。
		std::unordered_map<UUID, EntityRecord>& GetAllMutable() { return entities_; }

		/// @brief オブジェクトまたは内部状態をクリアします。
		void Clear();

	private:
		std::unordered_map<UUID, EntityRecord> entities_;
	};

}