/// <file>Module.cpp</file>
/// <summary>
/// モジュールクラスの実装。
/// </summary>
/// <remarks>
/// Copyright (c) 2026 junya005
///
/// This software is released under the MIT License.
/// https://github.com/junya005/yamaneko-engine
/// </remarks>


<<<<<<<< HEAD:engine/director/include/yamaneko/director/scene/module/Module.cpp
#include "Module.h"
#include "../GameObject.h"
========
#include "yamaneko/director/scene/Module.h"
#include "yamaneko/director/scene/GameObject.h"
>>>>>>>> 95a82b9 ([Refactor] エンジンをcoreとdirectorへ分割):engine/director/src/scene/Module.cpp

namespace yamaneko_engine::director {
	void Module::Initialize() {
		OnInitialize();
	}

	void Module::Update(float delta_time) {
		if (!is_active_) return;
		OnUpdate(delta_time);
		for (auto& sub_module : sub_modules_) {
			if (sub_module) {
				sub_module->Update(delta_time);
			}
		}
	}

	void Module::Render() {
		if (!is_active_) return;
		OnRender();
		for (auto& sub_module : sub_modules_) {
			if (sub_module) {
				sub_module->Render();
			}
		}
	}

	GameObject* Module::GetGameObject() const { return owner_; }
	yamaneko_engine::Transform& Module::GetTransform() const { return owner_->transform; }
	RHIShader* Module::GetShader() const { return owner_->shader; }

}