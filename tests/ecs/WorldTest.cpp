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

/// @file WorldTest.h
/// Worldをテストする関数群の定義。

#pragma once
#include <gtest/gtest.h>
#include <entt/entt.hpp>
#include "yamaneko/core/ecs/World.h"
#include "yamaneko/core/ecs/components/UUIDComponent.h"
#include "yamaneko/core/ecs/components/EntityMetaComponent.h"
#include "yamaneko/core/ecs/components/HierarchyComponent.h"
#include "yamaneko/core/ecs/components/TransformComponent.h"

TEST(WorldTest, CreateEntityAndFind) {
	yamaneko_engine::World world;
	auto& registry = world.GetRegistry();

	auto entity = world.CreateEntity();
	
	// デフォルトコンポーネントが追加されていることを確認
	EXPECT_TRUE(registry.all_of<yamaneko_engine::UUIDComponent>(entity));
	EXPECT_TRUE(registry.all_of<yamaneko_engine::EntityMetaComponent>(entity));
	EXPECT_TRUE(registry.all_of<yamaneko_engine::HierarchyComponent>(entity));
	EXPECT_TRUE(registry.all_of<yamaneko_engine::TransformComponent>(entity));

	// UUIDComponentのUUIDを取得して、FindByUUIDで同じエンティティが返ることを確認
	auto& uuidComponent = registry.get<yamaneko_engine::UUIDComponent>(entity);
	auto foundEntity = world.FindByUUID(uuidComponent.id);
	EXPECT_EQ(entity, foundEntity);

	// GetUUIDで同じUUIDが返ることを確認
	auto uuid = world.GetUUID(entity);
	EXPECT_EQ(uuid, uuidComponent.id);

	EXPECT_NE(entity, entt::null);
}

TEST(WorldTest, ParentTest) {
	yamaneko_engine::World world;
	auto& registry = world.GetRegistry();

	auto grand_parent = world.CreateEntity("GrandParent");
	auto parent = world.CreateEntity("Parent");
	auto child = world.CreateEntity("Child");

	ASSERT_TRUE(world.SetParent(parent, grand_parent));
	ASSERT_TRUE(world.SetParent(child, parent));

	// 親子関係が正しく設定されていることを確認
	EXPECT_EQ(registry.get<yamaneko_engine::HierarchyComponent>(child).parent_id, parent);
	EXPECT_EQ(registry.get<yamaneko_engine::HierarchyComponent>(parent).children_ids.size(), 1);

	// 自分自身に親を設定しようとすると失敗することを確認
	EXPECT_FALSE(world.SetParent(parent, parent));

	// 直接の子に親を設定しようとすると失敗することを確認
	EXPECT_FALSE(world.SetParent(grand_parent, parent));

	// 孫を親に設定しようとすると失敗することを確認
	EXPECT_FALSE(world.SetParent(grand_parent, child));

	// IsActiveInHierarchyのテスト
	EXPECT_TRUE(world.IsActiveInHierarchy(child));
	
	// ルートを非アクティブにすると子も非アクティブになることを確認
	registry.get<yamaneko_engine::EntityMetaComponent>(grand_parent).is_active = false;
	EXPECT_FALSE(world.IsActiveInHierarchy(child));

	// RemoveParentのテスト
	ASSERT_TRUE(world.RemoveParent(child));
	ASSERT_TRUE(world.RemoveParent(parent));

	EXPECT_TRUE(registry.get<yamaneko_engine::HierarchyComponent>(child).parent_id == entt::null);
	EXPECT_TRUE(registry.get<yamaneko_engine::HierarchyComponent>(parent).parent_id == entt::null);	
}

TEST(WorldTest, DestroyEntityTest) {
	yamaneko_engine::World world;
	auto& registry = world.GetRegistry();

	auto parent = world.CreateEntity("Parent");
	auto child = world.CreateEntity("Child");

	ASSERT_TRUE(world.SetParent(child, parent));

	// 親を破棄すると子も破棄されることを確認
	ASSERT_TRUE(world.DestroyEntityImmidiate(parent));
	EXPECT_FALSE(registry.valid(parent));
	EXPECT_FALSE(registry.valid(child));

	// UUID逆引きマップからも削除されていることを確認
	EXPECT_FALSE(world.FindByUUID(world.GetUUID(parent)) != entt::null);

	// 存在しないエンティティを破棄しようとするとfalseが返ることを確認
	EXPECT_FALSE(world.DestroyEntityImmidiate(parent));
}

TEST(WorldTest, LazyDestroyTest) {
	yamaneko_engine::World world;
	auto& registry = world.GetRegistry();

	auto entity = world.CreateEntity("Entity");

	// 遅延破棄リクエストを出す
	world.RequestDestroyEntity(entity);

	// まだ破棄されていないことを確認
	EXPECT_TRUE(registry.valid(entity));

	// 遅延破棄リクエストを処理する
	world.ProcessPendingDestroyRequests();

	// 破棄されていることを確認
	EXPECT_FALSE(registry.valid(entity));
}

TEST(WorldTest, ClearTest) {
	yamaneko_engine::World world;
	auto& registry = world.GetRegistry();

	auto entity1 = world.CreateEntity("Entity1");
	auto entity2 = world.CreateEntity("Entity2");

	// ワールドをクリアする
	world.Clear();

	// すべてのエンティティが破棄されていることを確認
	EXPECT_FALSE(registry.valid(entity1));
	EXPECT_FALSE(registry.valid(entity2));

	// UUID逆引きマップも空であることを確認
	EXPECT_EQ(world.FindByUUID(world.GetUUID(entity1)), entt::null);
	EXPECT_EQ(world.FindByUUID(world.GetUUID(entity2)), entt::null);
}

