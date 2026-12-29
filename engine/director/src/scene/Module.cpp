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

/// @file Module.cpp
/// モジュールクラスの実装。


#include "yamaneko/director/scene/Module.h"
#include "yamaneko/director/scene/GameObject.h"

namespace yamaneko_engine::director {
	void Module::Initialize() {
		OnInitialize();
	}

	void Module::Update(float delta_time) {
		if (!is_active_) return;
		OnUpdate(delta_time);
		for (auto& child : children_) {
			if (child) {
				child->Update(delta_time);
			}
		}
	}

	void Module::Render() {
		if (!is_active_) return;
		OnRender();
		for (auto& child : children_) {
			if (child) {
				child->Render();
			}
		}
	}

	void Module::UIRender() {
		if (!is_active_) return;
		OnUIRender();
		for (auto& child : children_) {
			if (child) {
				child->UIRender();
			}
		}
	}

	GameObject* Module::GetGameObject() const { return owner_; }
	yamaneko_engine::Transform& Module::GetTransform() const { return owner_->GetTransform(); }
	RHIShader* Module::GetShader() const { return owner_->shader; }

}