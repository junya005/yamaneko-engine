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

/// @file GameObject.h
/// ゲームオブジェクトクラスの定義。

#pragma once
#include <entt/entt.hpp>
#include <string>
#include <vector>
#include <memory>
#include "yamaneko/core/ecs/World.h"
#include "yamaneko/core/math/Transform.h"
#include "yamaneko/director/renderer/3d/Model.h"
#include "yamaneko/director/rhi/RHIShader.h"
#include "Module.h"

namespace yamaneko_engine::director {
	class GameObject {
	public:
		std::unique_ptr<Model> model = nullptr;
		RHIShader* shader = nullptr;

		float radius = 1.0f;

		GameObject(World* world, 
					::entt::entity entity,
					const std::string& model_path,
					RHIShader* shader = nullptr);
		virtual ~GameObject() = default;

		/* ライフサイクルメソッド */

		void Initialize();
		void Update(float delta_time);
		void Render();
		void UIRender();

		// ECSへのファサードAPI
		::entt::entity GetEntity() const { return entity_; }
		UUID GetUUID() const { return world_->GetUUID(entity_); }
		bool IsValid() const { return world_ && world_->IsValid(entity_); }

		yamaneko_engine::Transform& GetTransform();
		const yamaneko_engine::Transform& GetTransform() const;
		const Matrix4& GetModelMatrix() const;

		const std::string& GetName() const;
		void SetName(const std::string& name);

		const std::string& GetTag() const;
		void SetTag(const std::string& tag);

		bool IsActive() const;
		void SetActive(bool active);
		bool IsActiveInHierarchy() const;

		bool SetParent(GameObject* new_parent);
		bool RemoveParent();

		void Destroy() { 
			if (is_request_destroyed_) return;

			is_request_destroyed_ = true;
			world_->RequestDestroyEntity(entity_); 

			for(auto& module : modules_) {
				if (module) {
					module->OnDestroy();
				}
			}

			modules_.clear();
		}

		bool IsRequestDestroyed() const { return is_request_destroyed_; }

		// Module管理API

		template<typename T, typename... Args>
		T* AddModule(Args&&... args) {
			auto module = std::make_unique<T>(std::forward<Args>(args)...);
			T* module_ptr = module.get();
			module_ptr->SetOwner(this);
			modules_.push_back(std::move(module));
			module_ptr->Initialize();
			return module_ptr;
		}

		/// @brief モジュールを取得します。指定された型のモジュールが存在しない場合は nullptr を返します。
		/// @tparam T 取得したいモジュールの型
		/// @return 指定された型のモジュールへのポインタ、存在しない場合は nullptr
		template<typename T>
		T* GetModule() {
			for (auto& module : modules_) {
				if (T* casted_module = dynamic_cast<T*>(module.get())) {
					return casted_module;
				}
			}
			return nullptr;
		}
	private:
		World* world_ = nullptr;
		::entt::entity entity_ = ::entt::null;
		std::vector<std::unique_ptr<Module>> modules_;
		bool is_request_destroyed_ = false;
	};
}
