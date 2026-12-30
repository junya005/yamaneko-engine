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

/// @file GameObject.cpp
/// ゲームオブジェクトクラスの実装。

#include "yamaneko/director/scene/GameObject.h"
#include "yamaneko/core/ecs/components/TransformComponent.h"
#include "yamaneko/core/ecs/components/EntityMetaComponent.h"

namespace yamaneko_engine::director {
	GameObject::GameObject(
		World* world, 
		::entt::entity entity, 
		const std::string& model_path, 
		RHIShader* shader
	) : 
		world_(world),
		entity_(entity), 
		shader(shader) 
	{
		if (!model_path.empty()) {
			model = std::make_unique<Model>(model_path.c_str());
		}
	}

	void GameObject::Initialize() {
			for(auto& module : modules_) {
				if (module) {
					module->Initialize();
				}
			}
		}

	void GameObject::Update(float delta_time) {
		if (!IsActiveInHierarchy()) return;

		for(auto& module : modules_) {
			if (module) {
				module->Update(delta_time);
			}
		}
	}

	void GameObject::Render() {
		if (!IsActiveInHierarchy()) return;

		if (model && shader) {
			shader->SetMat4("model", GetModelMatrix());
			model->Draw(*shader);
		}

		for(auto& module : modules_) {
			if (module) {
				module->Render();
			}
		}
	}

	void GameObject::UIRender() {
		if (!IsActiveInHierarchy()) return;
		for(auto& module : modules_) {
			if (module) {
				module->UIRender();
			}
		}
	}

	yamaneko_engine::Transform& GameObject::GetTransform() {
		return world_->GetRegistry().get<TransformComponent>(entity_).local;
	}

	const yamaneko_engine::Transform& GameObject::GetTransform() const {
		return world_->GetRegistry().get<TransformComponent>(entity_).local;
	}

	const Matrix4& GameObject::GetModelMatrix() const {
		return world_->GetRegistry().get<TransformComponent>(entity_).world_matrix;
	}

	const std::string& GameObject::GetName() const {
		return world_->GetRegistry().get<EntityMetaComponent>(entity_).name;
	}

	void GameObject::SetName(const std::string& name) {
		world_->GetRegistry().get<EntityMetaComponent>(entity_).name = name;
	}

	const std::string& GameObject::GetTag() const {
		return world_->GetRegistry().get<EntityMetaComponent>(entity_).tag;
	}

	void GameObject::SetTag(const std::string& tag) {
		world_->GetRegistry().get<EntityMetaComponent>(entity_).tag = tag;
	}

	bool GameObject::IsActive() const {
		return world_->GetRegistry().get<EntityMetaComponent>(entity_).is_active;
	}

	void GameObject::SetActive(bool active) {
		world_->GetRegistry().get<EntityMetaComponent>(entity_).is_active = active;
	}

	bool GameObject::IsActiveInHierarchy() const {
		return world_->IsActiveInHierarchy(entity_);
	}

	bool GameObject::SetParent(GameObject* new_parent) {
		if (!new_parent) return false;
		return world_->SetParent(entity_, new_parent->GetEntity());
	}

	bool GameObject::RemoveParent() {
		return world_->RemoveParent(entity_);
	}
}