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

/// @file TransformSystemTest.h
/// TransformSystemをテストする関数群の定義。

#include <gtest/gtest.h>
#include "yamaneko/core/ecs/systems/TransformSystem.h"
#include "yamaneko/core/ecs/components/TransformComponent.h"
#include "yamaneko/core/ecs/World.h"
#include "yamaneko/core/math/Math.h"
#include "yamaneko/core/math/Transform.h"

TEST(TransformSystemTest, UpdateTransformMatricesTest) {
	yamaneko_engine::World world;
	auto& registry = world.GetRegistry();

	// ルートエンティティを作成
	auto root_entity = world.CreateEntity("Root");
	auto& root_transform = registry.get<yamaneko_engine::TransformComponent>(root_entity);
	root_transform.local.position = yamaneko_engine::Vector3(1.0f, 0.0f, 0.0f);

	// 子エンティティを作成
	auto child_entity = world.CreateEntity("Child");
	auto& child_transform = registry.get<yamaneko_engine::TransformComponent>(child_entity);
	child_transform.local.position = yamaneko_engine::Vector3(0.0f, 1.0f, 0.0f);

	// 親子関係を設定
	ASSERT_TRUE(world.SetParent(child_entity, root_entity));

	// TransformSystemを更新
	yamaneko_engine::TransformSystem transform_system;
	transform_system.UpdateTransformMatrices(world);

	// ワールド行列が正しく計算されていることを確認
	EXPECT_EQ(root_transform.world_matrix, root_transform.local.GetModelMatrix());
	EXPECT_EQ(child_transform.world_matrix, root_transform.world_matrix * child_transform.local.GetModelMatrix());
}