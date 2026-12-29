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

/// @file World.h
/// ECSにおけるレジストリの公開、エンティティ管理、UUID逆引き、遅延破棄の提携処理を持つWorldクラスの宣言。

#pragma once
#include <entt/entt.hpp>
#include <unordered_map>
#include <string>
#include "yamaneko/core/UUID.h"

namespace yamaneko_engine {
	/// @brief ECSにおけるレジストリの公開、エンティティ管理、UUID逆引き、遅延破棄の提携処理を持つWorldクラス
	class World {
	public:
		World() = default;
		~World() = default;

		World(const World&) = delete;
		World& operator=(const World&) = delete;

		entt::registry& GetRegistry() { return registry_; }
		const entt::registry& GetRegistry() const { return registry_; }

		entt::entity CreateEntity(const std::string& name = "Entity", const std::string& tag = "");

		bool DestroyEntityImmidiate(entt::entity entity);

		void RequestDestroyEntity(entt::entity entity);

		void ProcessPendingDestroyRequests();

		bool SetParent(entt::entity child, entt::entity new_parent);

		bool RemoveParent(entt::entity child);

		entt::entity FindByUUID(const UUID& uuid) const;
		UUID GetUUID(entt::entity entity) const;
		bool IsValid(entt::entity entity) const;
		bool IsActiveInHierarchy(entt::entity entity) const;

		void Clear();

	private:
		entt::registry registry_;
		std::unordered_map<UUID, entt::entity> uuid_to_entity_map_;
	};
}
