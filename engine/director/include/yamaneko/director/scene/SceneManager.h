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
/// 複数シーンの管理を行うクラスの宣言。

#pragma once

#include <memory>
#include "Scene.h"

namespace yamaneko_engine::director {
	class SceneManager {
	public:
		SceneManager(std::unique_ptr<Scene> initial_scene);
		~SceneManager();

		SceneManager(const SceneManager&) = delete;
		SceneManager& operator=(const SceneManager&) = delete;

		/* ライフサイクルメソッド */
		// これらのメソッドは、ゲームループの各フレームで呼び出されることを想定しています。

		/// @brief 経過時間に基づいてシーンの更新処理を呼び出します。
		/// @param delta_time 前回の更新からの経過時間（秒）です。
		void Update(float delta_time);

		/// @brief フレームにおけるシーンの描画処理を呼び出します。
		void Render();

		/// @brief フレームにおけるシーンのUI描画処理を呼び出します。
		void OnUIRender();

		/* シーン操作メソッド */

		/// @brief クラス名からシーン変更を要求します。
		/// @tparam T 遷移先クラスの型
		template<typename T, typename... Args>
		void ChangeScene(Args&&... args) {
			RequestSceneChange(std::make_unique<T>(std::forward<Args>(args)...));
		}

		/// @brief 文字列で指定されたシーン名に基づいてシーン変更を要求します。
		/// @param scene_name 変更先のシーン名です。
		void ChangeScene(std::string scene_name);

		/// @brief シーンをシーン管理に追加します。
		/// @param scene 追加する Scene オブジェクトの一意所有ポインタです。関数呼び出し後、所有権は受け取り側に移動します。
		void AddScene(std::unique_ptr<Scene> scene);

		/* ゲッター及びセッター */

		static SceneManager* GetInstance();

		/// @brief 現在のシーンを取得します。
		/// @return 現在のシーンへのポインタです。
		Scene* GetCurrentScene();

	private:
		// 遷移処理のための内部メソッド

		void RequestSceneChange(std::unique_ptr<Scene> new_scene);
		void RequestSceneChange(std::string scene_name);
		void ProcessTransition();

	private:
		struct Impl;
		std::unique_ptr<Impl> impl_;
	};
}
