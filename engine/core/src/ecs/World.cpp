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

/// @file World.cpp
/// ECSにおけるレジストリの公開、エンティティ管理、UUID逆引き、遅延破棄の提携処理を持つWorldクラスの実装。

#include "yamaneko/core/ecs/World.h"
#include "yamaneko/core/ecs/components/EntityMetaComponent.h"
#include "yamaneko/core/ecs/components/UUIDComponent.h"
#include "yamaneko/core/ecs/components/TransformComponent.h"
#include "yamaneko/core/ecs/components/HierarchyComponent.h"
#include "yamaneko/core/ecs/components/PendingDestroyTag.h"

namespace yamaneko_engine {
	entt::entity World::CreateEntity(const std::string& name, const std::string& tag) {
		entt::entity entity = registry_.create();
		registry_.emplace<EntityMetaComponent>(entity, UUID::Generate().ToString(), name, true);
		registry_.emplace<UUIDComponent>(entity, UUID::Generate());
		registry_.emplace<TransformComponent>(entity);
		registry_.emplace<HierarchyComponent>(entity);

		uuid_to_entity_map_[registry_.get<UUIDComponent>(entity).id] = entity;
		return entity;
	}

	bool World::DestroyEntityImmidiate(entt::entity entity) {
		if (!registry_.valid(entity)) {
			return false;
		}

		auto view = registry_.view<HierarchyComponent>();
		auto it = view.find(entity);
		for (auto child : view.get<HierarchyComponent>(entity).children_ids) {
			// 再帰的に子エンティティを破棄
			DestroyEntityImmidiate(child);
		}

		uuid_to_entity_map_.erase(registry_.get<UUIDComponent>(entity).id);
		registry_.destroy(entity);
		return true;
	}

	void World::RequestDestroyEntity(entt::entity entity) {
		if (registry_.valid(entity)) {
			registry_.emplace<PendingDestroyTag>(entity);
		}
	}

	void World::ProcessPendingDestroyRequests() {
		std::vector<entt::entity> pending;
		
		// collection破壊を防ぐために、まず破棄予定のエンティティを収集
		auto view = registry_.view<PendingDestroyTag>();
		for (auto entity : view) {
			pending.push_back(entity);
		}

		// 子のエンティティの重複破棄については、
		// DestroyEntityImmidiate内で既に削除されたエンティティが弾かれるため、この処理で問題ない
		for (auto entity : pending) {
			DestroyEntityImmidiate(entity);
		}
	}

	bool World::SetParent(entt::entity child, entt::entity new_parent) {
		if (!registry_.valid(child) || !registry_.valid(new_parent)) {
			return false;
		}

		auto& child_hierarchy = registry_.get<HierarchyComponent>(child);
		auto& new_parent_hierarchy = registry_.get<HierarchyComponent>(new_parent);

		// すでに親の子に含まれている場合は、重複追加を避けるために設定を拒否
		if (child_hierarchy.parent_id == new_parent) {
			return false;
		}

		// 子の子に新しい親が含まれている場合は、循環参照を避けるために設定を拒否
		entt::entity current = new_parent;
		while (current != entt::null) {
			if (current == child) {
				return false;
			}
			current = registry_.get<HierarchyComponent>(current).parent_id;
		}

		
		// 既に親がいる場合は、古い親から子を削除
		if (child_hierarchy.parent_id != entt::null) {
			auto& old_parent_hierarchy = registry_.get<HierarchyComponent>(child_hierarchy.parent_id);
			old_parent_hierarchy.children_ids.erase(
				std::remove(old_parent_hierarchy.children_ids.begin(), old_parent_hierarchy.children_ids.end(), child),
				old_parent_hierarchy.children_ids.end()
			);
		}

		child_hierarchy.parent_id = new_parent;
		new_parent_hierarchy.children_ids.push_back(child);
		return true;
	}

	bool World::RemoveParent(entt::entity child) {
		if (!registry_.valid(child)) {
			return false;
		}

		auto& child_hierarchy = registry_.get<HierarchyComponent>(child);
		if (child_hierarchy.parent_id == entt::null) {
			return false;
		}

		auto& parent_hierarchy = registry_.get<HierarchyComponent>(child_hierarchy.parent_id);
		parent_hierarchy.children_ids.erase(
			std::remove(parent_hierarchy.children_ids.begin(), parent_hierarchy.children_ids.end(), child),
			parent_hierarchy.children_ids.end()
		);

		child_hierarchy.parent_id = entt::null;
		return true;
	}

	entt::entity World::FindByUUID(const UUID& uuid) const {
		auto it = uuid_to_entity_map_.find(uuid);
		if (it != uuid_to_entity_map_.end()) {
			return it->second;
		}
		return entt::null;
	}

	UUID World::GetUUID(entt::entity entity) const {
		if (!registry_.valid(entity)) {
			return UUID::GetNil();
		}
		return registry_.get<UUIDComponent>(entity).id;
	}

	bool World::IsValid(entt::entity entity) const {
		return registry_.valid(entity);
	}

	bool World::IsActiveInHierarchy(entt::entity entity) const {
		if (!registry_.valid(entity)) {
			return false;
		}

		auto& meta = registry_.get<EntityMetaComponent>(entity);
		if (!meta.is_active) {
			return false;
		}

		// 親がいる場合は、ルートまで再帰的に親のアクティブ状態を確認
		auto& hierarchy = registry_.get<HierarchyComponent>(entity);
		if (hierarchy.parent_id != entt::null) {
			return IsActiveInHierarchy(hierarchy.parent_id);
		}

		return true;
	}

	void World::Clear() {
		registry_.clear();
		uuid_to_entity_map_.clear();
	}
}