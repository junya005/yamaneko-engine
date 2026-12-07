/// <file>Input.h</file>
/// <summary>
/// APIのハードウェア入力を仲介するクラスの宣言。
/// </summary>
/// <remarks>
/// Copyright (c) 2026 junya005
///
/// https://github.com/junya005/yamaneko-engine
/// </remarks>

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
