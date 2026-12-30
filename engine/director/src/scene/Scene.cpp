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

/// @file Scene.cpp
/// シーンクラスの実装。

#include "yamaneko/director/scene/Scene.h"
#include "yamaneko/core/ecs/systems/TransformSystem.h"

namespace yamaneko_engine::director {
	GameObject* Scene::CreateGameObject(const std::string& name, const std::string& tag, const std::string& model_path, RHIShader* shader) {
		auto entity = world_->CreateEntity(name, tag);
		auto game_object = new GameObject(world_.get(), entity, model_path, shader);
		game_objects_.emplace(entity, std::unique_ptr<GameObject>(game_object));
		return game_object;
	}

	void Scene::DestroyGameObject(GameObject* game_object) {
		if (!game_object) return;
		auto entity = game_object->GetEntity();
		world_->RequestDestroyEntity(entity);
		game_objects_.erase(entity);
	}

	GameObject* Scene::FindGameObjectByUUID(const UUID& uuid) {
		auto entity = world_->FindByUUID(uuid);
		if (entity == ::entt::null) return nullptr;
		auto it = game_objects_.find(entity);
		if (it != game_objects_.end()) {
			return it->second.get();
		}
		return nullptr;
	}

	std::vector<GameObject*> Scene::GetAllGameObjectsByTag(const std::string& tag) {
		std::vector<GameObject*> result;
		for (const auto& pair : game_objects_) {
			if (pair.second->GetTag() == tag) {
				result.push_back(pair.second.get());
			}
		}
		return result;
	}

	void Scene::Enter() {
		OnEnter();
	}

	void Scene::Exit() {
		OnExit();
		for (auto& pair : game_objects_) {
			pair.second->Destroy();
		}
		game_objects_.clear();
	}

	void Scene::Update(float deltaTime) {
		// 新規追加による再マッピングの対策として、スナップショットを作成してから更新を行う
		for(auto& pair : game_objects_) {
			if (pair.second && pair.second->IsValid()) {
				pair.second->Update(deltaTime);
			}
		}

		OnUpdate(deltaTime);

		world_->ProcessPendingDestroyRequests();
		std::erase_if(game_objects_, [](const auto& pair) {
			return !pair.second || !pair.second->IsValid();
		});

		TransformSystem::UpdateTransformMatrices(*world_);
	}

	void Scene::Render() {
		for (auto& pair : game_objects_) {
			pair.second->Render();
		}
		OnRender();
	}

	void Scene::UIRender() {
		for (auto& pair : game_objects_) {
			pair.second->UIRender();
		}
		OnUIRender();
	}
}