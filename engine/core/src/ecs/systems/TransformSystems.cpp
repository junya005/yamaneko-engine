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

/// @file TransformSystem.cpp
/// ECSにおけるエンティティの変換情報を表すコンポーネントの宣言。

#include "yamaneko/core/ecs/systems/TransformSystem.h"
#include <entt/entt.hpp>
#include "yamaneko/core/ecs/components/TransformComponent.h"
#include "yamaneko/core/ecs/components/HierarchyComponent.h"
#include "yamaneko/core/math/Math.h"
#include "yamaneko/core/math/Transform.h"

namespace yamaneko_engine {
	void TransformSystem::UpdateTransformMatrices(World& world) {
		// すべてのエンティティのTransformComponentを取得
		auto& registry = world.GetRegistry();
		auto view = registry.view<TransformComponent, HierarchyComponent>();

		// ルートのエンティティを厳選
		std::vector<::entt::entity> root_entities;
		for (auto entity : view) {
			const auto& hierarchy = view.get<HierarchyComponent>(entity);
			if (hierarchy.parent_id == ::entt::null) {
				root_entities.push_back(entity);
			}
		}

		// ルートエンティティから再帰的にワールド行列を更新
		// 再帰的に行うラムダ関数
		auto recursive_update = [&](auto&& self, ::entt::entity entity, const Matrix4& parent_world_matrix) -> void {
			auto& transform = view.get<TransformComponent>(entity);
			transform.world_matrix = parent_world_matrix * transform.local.GetModelMatrix();
			const auto& hierarchy = view.get<HierarchyComponent>(entity);
			for (auto child : hierarchy.children_ids) {
				self(self, child, transform.world_matrix);
			}
		};

		// ルートエンティティから再帰的に更新
		for (auto root_entity : root_entities) {
			auto& root_transform = view.get<TransformComponent>(root_entity);
			root_transform.world_matrix = root_transform.local.GetModelMatrix();
			const auto& root_hierarchy = view.get<HierarchyComponent>(root_entity);
			for (auto child : root_hierarchy.children_ids) {
				recursive_update(recursive_update, child, root_transform.world_matrix);
			}
		}
	}
}
