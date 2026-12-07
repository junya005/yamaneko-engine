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

/// @file SceneManager.h
/// シーンマネージャークラスの宣言。

#pragma once

#include <memory>
#include "Scene.h"

namespace yamaneko_engine::director::SceneManager {
	/// @brief シーンマネージャーを初期化します。
	/// @param initial_scene 初期シーン
	void Initialize(std::unique_ptr<Scene> initial_scene);

	/// @brief シーンマネージャーのシャットダウン処理を行います。
	void Shutdown();

	/// @brief 現在シーンの更新処理を行います。
	/// @param deltaTime デルタタイム
	void Update(float deltaTime);

	/// @brief 現在シーンの描画処理を行います。
	void Render();

	/// @brief 現在シーンのUI描画処理を行います。
	void OnUIRender();

	/// @brief クラス名からシーン変更を要求します。
	/// @tparam T 遷移先クラスの型
	template<typename T, typename... Args>
	void ChangeScene(Args&&... args);

	/// @brief 文字列で指定されたシーン名に基づいてシーン変更を要求します。
	/// @param scene_name 変更先のシーン名です。
	void ChangeScene(std::string scene_name);

	/// @brief 新しいシーンへの切り替えを要求します。
	/// @param new_scene 切り替え先のシーンを所有権付きで保持する `std::unique_ptr<Scene>` です。
	void RequestSceneChange(std::unique_ptr<Scene> new_scene);

	/// @brief 文字列で指定されたシーン名に基づいて新しいシーンへの切り替えを要求します。
	/// @param scene_name 変更先のシーン名です。
	void RequestSceneChange(std::string scene_name);

	/// @brief 現在のシーンを取得します。
	/// @return 現在のシーンへのポインタです。
	Scene* GetCurrentScene();

	/// @brief シーンをシーン管理に追加します。
	/// @param scene 追加する Scene オブジェクトの一意所有ポインタです。関数呼び出し後、所有権は受け取り側に移動します。
	void AddScene(std::unique_ptr<Scene> scene);
}
