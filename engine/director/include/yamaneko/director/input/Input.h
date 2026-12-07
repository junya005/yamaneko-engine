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

/// @file Input.h
/// APIのハードウェア入力を仲介するクラスの宣言。

#pragma once
#include <memory>
#include <SDL2/SDL.h>
#include "yamaneko/core/math/Math.h"
#include "KeyCode.h"

namespace yamaneko_engine::director {
	class Input {
	public:
		Input();
		~Input();

		Input(const Input&) = delete;
		Input& operator=(const Input&) = delete;

		void BeginFrame();

		void NotifyKeyDown(KeyCode keycode);
		void NotifyKeyUp(KeyCode keycode);
		void NotifyMouseButtonDown(MouseButton button);
		void NotifyMouseButtonUp(MouseButton button);
		void NotifyMouseMove(float x, float y);
		void NotifyMouseWheel(float wheel_delta);
		void ClearAllInputStates();

		// 静的ファサード
		static bool GetKey(KeyCode keycode);
		static bool GetKeyDown(KeyCode keycode);
		static bool GetKeyUp(KeyCode keycode);

		static bool GetMouseButton(MouseButton button);
		static bool GetMouseButtonDown(MouseButton button);
		static bool GetMouseButtonUp(MouseButton button);

		static Vector2 GetMousePosition();
		static Vector2 GetMouseDelta();
		static float GetMouseWheel();

		static Input* Get();

	private:
		struct Impl;
		std::unique_ptr<Impl> impl_;
	};
}
