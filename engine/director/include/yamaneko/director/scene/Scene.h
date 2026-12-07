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
/// シーンクラスの宣言。

#pragma once

#include <vector>
#include <memory>
#include "GameObject.h"

namespace yamaneko_engine::director {
	class Scene {
	public:
		Scene(std::string name) : name_(name) {};

		~Scene() {
			OnDestory();
		};
	
		/// @brief ゲームオブジェクトをシーンに追加します。
		/// @param game_object 追加する GameObject オブジェクトの一意所有ポインタです。関数呼び出し後、所有権は受け取り側に移動します。
		void AddGameObject(std::unique_ptr<GameObject> game_object) {
			game_objects_.push_back(std::move(game_object));
		}

		/// @brief ゲームオブジェクトをシーンから削除します。
		/// @param game_object 削除する GameObject オブジェクトへのポインタです。
		void RemoveGameObject(GameObject* game_object) {
			game_objects_.erase(
				std::remove_if(
					game_objects_.begin(),
					game_objects_.end(),
					[game_object](const std::unique_ptr<GameObject>& obj) {
						return obj.get() == game_object;
					}
				),
				game_objects_.end()
			);
		}

		/// @brief 条件に一致するゲームオブジェクトをシーンから削除します。
		/// @param predicate 削除するゲームオブジェクトを判定する述語関数です。
		void RemoveGameObjects(std::function<bool(const std::unique_ptr<GameObject>&)> predicate) {
			game_objects_.erase(
				std::remove_if(
					game_objects_.begin(),
					game_objects_.end(),
					predicate
				),
				game_objects_.end()
			);
		}

		/// @brief 指定されたタグを持つゲームオブジェクトをシーンから削除します。
		/// @param tag 削除するゲームオブジェクトのタグです。
		void RemoveGameObjectByTag(const std::string& tag) {
			game_objects_.erase(
				std::remove_if(
					game_objects_.begin(),
					game_objects_.end(),
					[&tag](const std::unique_ptr<GameObject>& obj) {
						return obj->tag == tag;
					}
				),
				game_objects_.end()
			);
		}

		/// @brief 指定されたタグを持つすべてのゲームオブジェクトを取得します。
		/// @param tag 取得するゲームオブジェクトのタグです。
		/// @return 指定されたタグを持つゲームオブジェクトのポインタのベクターです。
		std::vector<GameObject*> GetAllGameObjectsByTag(const std::string& tag) {
			std::vector<GameObject*> result;
			for (auto& game_object : game_objects_) {
				if (game_object && game_object->tag == tag) {
					result.push_back(game_object.get());
				}
			}
			return result;
		}

		/// @brief シーンに入るときに呼び出されます。
		/// このメソッドは自動的に呼び出されるため、ユーザーが直接呼び出す必要はありません。
		void Enter() {
			OnEnter();
		}

		/// @brief 終了処理を実行します。
		/// このメソッドは自動的に呼び出されるため、ユーザーが直接呼び出す必要はありません。
		void Exit() {
			OnExit();
		}

		/// @brief すべてのゲームオブジェクトを更新し、その後に追加の更新処理を実行します。
		/// このメソッドは自動的に呼び出されるため、ユーザーが直接呼び出す必要はありません。
		/// @param deltaTime 前回の更新からの経過時間（通常は秒単位）です。各オブジェクトの更新処理に渡されます。
		void Update(float deltaTime) {
			for (auto& game_object : game_objects_) {
				if (game_object) {
					game_object->Update(deltaTime);
				}
			}

			OnUpdate(deltaTime);
		}

		/// @brief 保持しているすべてのゲームオブジェクトを描画し、その後に追加のレンダリング処理を実行します。
		void Render() {
			for (auto& game_object : game_objects_) {
				if (game_object) {
					game_object->Draw();
				}
			}
			OnRender();
		}

		/// @brief UIの描画処理を実行します。
		void UIRender() {
			OnUIRender();
		}

		/// @brief シーンの名前を取得します。
		/// @return シーンの名前。
		std::string GetName() const { return name_; }

	protected:
		virtual void OnEnter() {}
		virtual void OnExit() {}
		virtual void OnUpdate(float deltaTime) { (void)deltaTime; }
		virtual void OnRender() {}
		virtual void OnUIRender() {}
		virtual void OnDestory() {}

	private:
		std::string name_;
		std::vector<std::unique_ptr<GameObject>> game_objects_;
	};
}
