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

/// @file SceneManager.cpp
/// シーンマネージャークラスの実装。

#include "yamaneko/director/scene/SceneManager.h"
#include "yamaneko/director/scene/Scene.h"
#include "yamaneko/core/debug/Log.h"

namespace yamaneko_engine::director {
	struct SceneManager::Impl {
		std::unordered_map<std::string, std::unique_ptr<Scene>> scene_list;
		Scene* current_scene = nullptr;
		Scene* next_scene = nullptr;
		bool has_pending_transition = false;
		inline static SceneManager* active_instance = nullptr;
	};

	SceneManager::SceneManager(std::unique_ptr<Scene> initial_scene) : impl_(std::make_unique<Impl>()) {
		impl_->active_instance = this;

		if (initial_scene) {
			const std::string scene_name = initial_scene->GetName();
			impl_->scene_list[scene_name] = std::move(initial_scene);
			impl_->current_scene = impl_->scene_list[scene_name].get();
			impl_->current_scene->Enter();
		}
	}

	SceneManager::~SceneManager() {
		if (impl_->current_scene) {
			impl_->current_scene->Exit();
			impl_->current_scene = nullptr;
		}

		impl_->next_scene = nullptr;
		impl_->has_pending_transition = false;
		Impl::active_instance = nullptr;
	}

	void SceneManager::Update(float deltaTime) {
		// 遅延シーン遷移を適用
		ProcessTransition();

		if (impl_->current_scene) {
			impl_->current_scene->Update(deltaTime);
		}
	}

	void SceneManager::Render() {
		if (impl_->current_scene) {
			impl_->current_scene->Render();
		}
	}

	void SceneManager::OnUIRender() {
		if (impl_->current_scene) {
			impl_->current_scene->UIRender();
		}
	}

	void SceneManager::ChangeScene(std::string scene_name) {
		RequestSceneChange(scene_name);
	}
	
	void SceneManager::AddScene(std::unique_ptr<Scene> scene) {
		if (!scene) return;
		impl_->scene_list[scene->GetName()] = std::move(scene);
	}

	SceneManager* SceneManager::GetInstance() {
		return Impl::active_instance;
	}

	Scene* SceneManager::GetCurrentScene() {
		return impl_->current_scene;
	}

	void SceneManager::RequestSceneChange(std::string scene_name) {
		const auto it = impl_->scene_list.find(scene_name);
		if (it == impl_->scene_list.end() || !it->second) {
			Log::Write(Log::LogLevel::Error, "SceneManager", "Cancelled scene change. Scene not found: " + scene_name);
			return;
		}

		impl_->next_scene = it->second.get();
		impl_->has_pending_transition = true;
	}

	void SceneManager::RequestSceneChange(std::unique_ptr<Scene> new_scene) {
		if (!new_scene) return;

		const std::string scene_name = new_scene->GetName();
		impl_->scene_list[scene_name] = std::move(new_scene);
		impl_->next_scene = impl_->scene_list[scene_name].get();
		impl_->has_pending_transition = true;
	}

	void SceneManager::ProcessTransition() {
		if (!impl_->has_pending_transition || !impl_->next_scene) {
			return;
		}

		if (impl_->current_scene) {
			impl_->current_scene->Exit();
		}

		impl_->current_scene = impl_->next_scene;
		impl_->next_scene = nullptr;
		impl_->has_pending_transition = false;
		impl_->current_scene->Enter();
	}
}