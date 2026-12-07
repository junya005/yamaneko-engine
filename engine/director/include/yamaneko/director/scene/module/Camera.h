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

/// @file Camera.h
/// カメラモジュールクラスの宣言。

#pragma once

#include <memory>
#include "yamaneko/director/scene/Module.h"
#include "yamaneko/director/scene/ViewInfo.h"

namespace yamaneko_engine::director {
	class Camera : public Module {
	public:
		void OnInitialize() {
			camera_ = std::make_unique<ViewInfo>(false);
		}

		void OnUpdate(float delta_time) override {
			if (camera_->current != camera_.get()) return;

			camera_->transform = GetTransform();

			RHIShader* shader = GetShader();
			if (!shader) return;

			// ビュー行列の作成
			Matrix4 view = Matrix4(1.0f);
			view = camera_->GetViewMatrix();

			// プロジェクション行列の作成
			Matrix4 projection = Matrix4(1.0f);
			projection = camera_->GetProjectionMatrix();

			shader->SetMat4("view", view);
			shader->SetMat4("projection", projection);
		}

	private:
		std::unique_ptr<ViewInfo> camera_;
	};
}