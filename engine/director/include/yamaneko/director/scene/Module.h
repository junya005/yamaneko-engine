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

/// @file Module.h
/// モジュールクラスの宣言。

#pragma once

#include <vector>
#include <memory>
#include "yamaneko/core/math/Transform.h"

namespace yamaneko_engine::director {
	class GameObject;
    struct Transform;
    class RHIShader;

	class Module {
	public:
		virtual ~Module() = default;
		void Initialize();
		void Update(float delta_time);
		void Render();
		void UIRender();
		virtual void OnDestroy() {}

		void SetOwner(GameObject* owner) { owner_ = owner; }

		template<typename T, typename... Args>
		T* AddChildModule(Args&&... args) {
			auto child = std::make_unique<T>(std::forward<Args>(args)...);
			T* child_ptr = child.get();
			child_ptr->SetParentModule(this);
			children_.push_back(std::move(child));
			child_ptr->Initialize();
			return child_ptr;
		}

		/// @brief サブモジュール一覧から、指定した型のサブモジュールを取得します。
		/// @tparam T 取得したいサブモジュールの型です。
		/// @return 指定した型に一致する最初のサブモジュールへのポインタを返します。見つからない場合は nullptr を返します。
		template<typename T>
		T* GetChildModule() {
			for (auto& child : children_) {
				if (T* casted_child = dynamic_cast<T*>(child.get())) {
					return casted_child;
				}
			}
			return nullptr;
		}

		GameObject* GetGameObject() const;
		yamaneko_engine::Transform& GetTransform() const;
		RHIShader* GetShader() const;

	protected:
		virtual void OnInitialize() {};
		virtual void OnUpdate(float delta_time) {};
		virtual void OnRender() {};
		virtual void OnUIRender() {};

	private:
		bool is_active_ = true;
		GameObject* owner_ = nullptr;
		std::vector<std::unique_ptr<Module>> children_;
	};
}