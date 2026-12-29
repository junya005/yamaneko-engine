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

/// @file Scene.h
/// ユーザーがアプリケーション上のオブジェクトを操作するためのファサードとして機能するクラスの宣言。

#pragma once

#include <vector>
#include <memory>
#include <string>
#include <unordered_map>
#include "yamaneko/core/ecs/World.h"
#include "yamaneko/core/UUID.h"
#include "GameObject.h"	

namespace yamaneko_engine::director {
	class Scene {
	public:
		explicit Scene(std::string name) : name_(std::move(name)), world_(std::make_unique<World>()) {}
		virtual ~Scene() = default;

		const std::string& GetName() const { return name_; }

		World& GetWorld() { return *world_; }
		const World& GetWorld() const { return *world_; }
	
		/// @brief ゲームオブジェクトを作成し、シーンに追加します。
		/// @param name ゲームオブジェクトの名前です。デフォルトは "GameObject" です。
		/// @param tag ゲームオブジェクトのタグです。デフォルトは空文字列です。
		/// @param model_path ゲームオブジェクトのモデルパスです。デフォルトは空文字列です。
		/// @param shader ゲームオブジェクトのシェーダーです。デフォルトは nullptr です。
		/// @return 作成されたゲームオブジェクトへのポインタです。
		GameObject* CreateGameObject(const std::string& name = "GameObject",
									 const std::string& tag = "",
									 const std::string& model_path = "",
									 RHIShader* shader = nullptr);

		/// @brief 指定されたゲームオブジェクトをシーンから削除します。
		void DestroyGameObject(GameObject* game_object);

		/// @brief 指定されたUUIDを持つゲームオブジェクトをシーンから検索します。
		/// @param uuid 検索するゲームオブジェクトのUUIDです。
		/// @return 指定されたUUIDを持つゲームオブジェクトへのポインタです。見つからない場合はnullptrを返します。
		GameObject* FindGameObjectByUUID(const UUID& uuid);

		/// @brief 指定されたタグを持つすべてのゲームオブジェクトを取得します。
		/// @param tag 取得するゲームオブジェクトのタグです。
		/// @return 指定されたタグを持つゲームオブジェクトのポインタのベクターです。
		std::vector<GameObject*> GetAllGameObjectsByTag(const std::string& tag);

		/* ライフサイクルメソッド */

		/// @brief シーンがアクティブになったときに呼び出されるメソッドです。
		void Enter();

		/// @brief シーンが非アクティブになったときに呼び出されるメソッドです。
		void Exit();

		/// @brief シーン内のすべてのゲームオブジェクトを更新します。
		/// @param deltaTime 前回の更新からの経過時間（通常は秒単位）です。
		void Update(float deltaTime);

		/// @brief 保持しているすべてのゲームオブジェクトを描画し、その後に追加のレンダリング処理を実行します。
		void Render();

		/// @brief 保持しているすべてのゲームオブジェクトのUI描画処理を実行し、その後に追加のUIレンダリング処理を実行します。
		void UIRender();

	protected:
		/* ライフサイクルメソッドのオーバーライド用 */

		virtual void OnEnter() {}
		virtual void OnExit() {}

		virtual void OnUpdate(float delta_time) {}
		virtual void OnRender() {}
		virtual void OnUIRender() {}

	private:
		std::string name_;
		std::unique_ptr<World> world_;
		std::unordered_map<::entt::entity, std::unique_ptr<GameObject>> game_objects_;
	};
}
