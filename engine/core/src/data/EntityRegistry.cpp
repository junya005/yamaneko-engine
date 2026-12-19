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

/// @file EntityRegistry.cpp
/// entityのデータを管理するクラスの実装。

#include "yamaneko/core/data/EntityRegistry.h"
#include "yamaneko/core/debug/Log.h"

namespace yamaneko_engine {
	EntityRecord& EntityRegistry::Create(const std::string& name, const std::string& tag) {
		EntityRecord new_entity;
		new_entity.id = UUID::Generate();
		new_entity.name = name;
		new_entity.tag = tag;
		new_entity.is_active = true;
		entities_[new_entity.id] = new_entity;
		return entities_[new_entity.id];
	}

	std::vector<UUID> EntityRegistry::Destroy(const UUID& entity_id) {
		std::vector<UUID> destroyed_entities;

		auto it = entities_.find(entity_id);
		if (it != entities_.end()) {
			// 子エンティティを再帰的に破棄
			for (const auto& child_id : it->second.children_ids) {
				auto child_destroyed_entities = Destroy(child_id);

				// 子エンティティの破棄されたIDを親の破棄リストに追加
				destroyed_entities.insert(destroyed_entities.end(), child_destroyed_entities.begin(), child_destroyed_entities.end());
			}

			destroyed_entities.push_back(it->first);

			UUID parent_id = entities_[it->second.parent_id].parent_id;
			entities_[parent_id].children_ids.erase(
				std::remove(
					entities_[parent_id].children_ids.begin(), 
					entities_[parent_id].children_ids.end(), 
					entity_id
				),
				entities_[parent_id].children_ids.end()
			);

			entities_.erase(it);
		}
		return destroyed_entities;
	}

	bool EntityRegistry::SetParent(const UUID& child_id, const UUID& new_parent_id) {
		if(!IsExist(child_id)) {
			LOG_WARNING("EntityRegistry", std::string("Child entity with ID") + child_id.ToString() + " does not exist.");
			return false;
		}

		// 自分と同じIDを親に設定しようとした場合のチェック
		if(child_id == new_parent_id) {
			LOG_WARNING("EntityRegistry", std::string("Cannot set entity with ID") + child_id.ToString() + " as its own parent.");
			return false;
		}

		// 旧親の子リストから削除
		UUID old_parent_id = entities_[child_id].parent_id;
		if (old_parent_id.IsValid())
		{
			auto it = entities_.find(old_parent_id);
			if (it != entities_.end()) {
				it->second.children_ids.erase(
					std::remove(it->second.children_ids.begin(), it->second.children_ids.end(), child_id),
					it->second.children_ids.end()
				);
			}
		}

		if (new_parent_id.IsValid())
		{
			auto it = entities_.find(new_parent_id);
			if (it != entities_.end()) {
				it->second.children_ids.push_back(child_id);
			}

			entities_[child_id].parent_id = new_parent_id;
		}

		return true;
	}

	bool EntityRegistry::IsExist(const UUID& entity_id) const {
		return entities_.find(entity_id) != entities_.end();
	}

	bool EntityRegistry::IsActive(const UUID& entity_id) const {
		auto it = entities_.find(entity_id);
		if (it == entities_.end()) {
			LOG_WARNING("EntityRegistry", std::string("Entity with ID") + entity_id.ToString() + " does not exist.");
			return false;
		}

		return it->second.is_active;
	}

	const EntityRecord* EntityRegistry::Find(const UUID& entity_id) const {
		auto it = entities_.find(entity_id);
		if (it == entities_.end()) {
			return nullptr;
		}

		return &(it->second);
	}

	const std::unordered_map<UUID, EntityRecord>& EntityRegistry::GetAll() const {
		return entities_;
	}

	void EntityRegistry::Clear() {
		entities_.clear();
	}
}