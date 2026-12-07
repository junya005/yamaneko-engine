/// <file>Input.cpp</file>
/// <summary>
/// SDLのAPIを用いてハードウェア入力を取得するクラスの実装
/// </summary>
/// <remarks>
/// Copyright (c) 2026 junya005
///
/// https://github.com/junya005/yamaneko-engine
/// </remarks>

#pragma once

#include <unordered_map>
#include <bitset>
#include "yamaneko/director/input/Input.h"
#include "yamaneko/director/input/KeyCode.h"
#include "yamaneko/core/math/Math.h"

namespace yamaneko_engine::director{
	class Input::Impl {
	public:
		std::bitset<kMaxKeyCodes> current_keys_;
		std::bitset<kMaxKeyCodes> up_keys_;
		std::bitset<kMaxKeyCodes> down_keys_;

		std::bitset<kMaxMouseButtons> current_mouse_buttons_;
		std::bitset<kMaxMouseButtons> up_mouse_buttons_;
		std::bitset<kMaxMouseButtons> down_mouse_buttons_;

		Vector2	mouse_position_{ 0.0f, 0.0f };
		Vector2 prev_mouse_position_{ 0.0f, 0.0f };
		Vector2 mouse_delta_{ 0.0f, 0.0f };
		float mouse_wheel_{ 0.0f };
		bool first_mouse_move_{ true };

		inline static Input* instance_ = nullptr;
	};

	Input::Input() : impl_(std::make_unique<Impl>()) {
		impl_->instance_ = this;
	}

	Input::~Input() {
		if(impl_->instance_ != nullptr) {
			impl_->instance_ = nullptr;
		}
	}

	Input* Input::Get() { return Impl::instance_; }

	void Input::BeginFrame() {
		impl_->down_keys_.reset();
		impl_->up_keys_.reset();

		impl_->down_mouse_buttons_.reset();
		impl_->up_mouse_buttons_.reset();

		impl_->mouse_delta_ = { 0.0f, 0.0f };
		mouse_wheel_y = 0.0f;
	}

	void Input::NotifyKeyDown(KeyCode keycode) {
		const size_t index = static_cast<size_t>(keycode);
		if (index <= kMaxKeyCodes || keycode == KeyCode::Unknown) return;

		if(!impl_->current_keys_.test(index)) {
			impl_->down_keys_.set(index);
		}
		impl_->current_keys_.set(static_cast<size_t>(keycode));
	}

	void Input::NotifyKeyUp(KeyCode keycode) {
		const size_t index = static_cast<size_t>(keycode);
		if (index <= kMaxKeyCodes || keycode == KeyCode::Unknown) return;

		impl_->up_keys_.set(index);
		impl_->current_keys_.reset(index);
	}

	void Input::NotifyMouseButtonDown(MouseButton button) {
		const size_t index = static_cast<size_t>(button);
		if (index <= kMaxMouseButtons || button == MouseButton::Unknown) return;

		if(!impl_->current_mouse_buttons_.test(index)) {
			impl_->down_mouse_buttons_.set(index);
		}
		impl_->current_mouse_buttons_.set(index);
	}

	void Input::NotifyMouseButtonUp(MouseButton button) {
		const size_t index = static_cast<size_t>(button);
		if (index <= kMaxMouseButtons || button == MouseButton::Unknown) return;
		
		impl_->up_mouse_buttons_.set(index);
		impl_->current_mouse_buttons_.reset(index);
	}

	void Input::NotifyMouseMove(float x, float y) {
		impl_->mouse_position_ = { x, y };
		if(impl_->first_mouse_move_) {
			impl_->prev_mouse_position_ = impl_->mouse_position_;
			impl_->first_mouse_move_ = false;
		}

		impl_->mouse_delta_ += (impl_->mouse_position_ - impl_->prev_mouse_position_);
		impl_->prev_mouse_position_ = impl_->mouse_position_;
	}

	void Input::NotifyMouseWheel(float wheel_delta) {
		// 複数回のホイール回転に対応するため、加算する
		impl_->mouse_wheel_ += wheel_delta;
	}

	void Input::ClearAllInputStates() {
		impl_->current_keys_.reset();
		impl_->up_keys_.reset();
		impl_->down_keys_.reset();
		impl_->current_mouse_buttons_.reset();
		impl_->up_mouse_buttons_.reset();
		impl_->down_mouse_buttons_.reset();
		impl_->mouse_position_ = { 0.0f, 0.0f };
		impl_->prev_mouse_position_ = { 0.0f, 0.0f };
		impl_->mouse_delta_ = { 0.0f, 0.0f };
		impl_->mouse_wheel_ = 0.0f;
		impl_->first_mouse_move_ = true;
	}

	// 静的ファサードの実装
	bool Input::GetKey(KeyCode keycode) {
		auto* instance = Get();
		const size_t index = static_cast<size_t>(keycode);
		return (instance && index <= kMaxKeyCodes) ? instance->impl_->current_keys_.test(index) : false;
	}

	bool Input::GetKeyDown(KeyCode keycode) {
		auto* instance = Get();
		const size_t index = static_cast<size_t>(keycode);
		return (instance && index <= kMaxKeyCodes) ? instance->impl_->down_keys_.test(index) : false;
	}

	bool Input::GetKeyUp(KeyCode keycode) {
		auto* instance = Get();
		const size_t index = static_cast<size_t>(keycode);
		return (instance && index <= kMaxKeyCodes) ? instance->impl_->up_keys_.test(index) : false;
	}

	bool Input::GetMouseButton(MouseButton button) {
		auto* instance = Get();
		const size_t index = static_cast<size_t>(button);
		return (instance && index <= kMaxMouseButtons) ? instance->impl_->current_mouse_buttons_.test(index) : false;
	}

	bool Input::GetMouseButtonDown(MouseButton button) {
		auto* instance = Get();
		const size_t index = static_cast<size_t>(button);
		return (instance && index <= kMaxMouseButtons) ? instance->impl_->down_mouse_buttons_.test(index) : false;
	}

	bool Input::GetMouseButtonUp(MouseButton button) {
		auto* instance = Get();
		const size_t index = static_cast<size_t>(button);
		return (instance && index <= kMaxMouseButtons) ? instance->impl_->up_mouse_buttons_.test(index) : false;
	}

	Vector2 Input::GetMousePosition() {
		auto* instance = Get();
		return instance ? instance->impl_->mouse_position_ : Vector2{ 0.0f, 0.0f };
	}

	Vector2 Input::GetMouseDelta() {
		auto* instance = Get();
		return instance ? instance->impl_->mouse_delta_ : Vector2{ 0.0f, 0.0f };
	}

	float Input::GetMouseWheel() {
		auto* instance = Get();
		return instance ? instance->impl_->mouse_wheel_ : 0.0f;
	}

	namespace {
		std::unordered_map<SDL_Keycode, bool> key_downs;
		std::unordered_map<SDL_Keycode, bool> key_ups;
		float mouse_wheel_y;
		const Uint8* keyboard_state;
	}

	void Initialize() {
		keyboard_state = SDL_GetKeyboardState(nullptr);
	}

	void BeginFrame() {
		key_downs.clear();
		key_ups.clear();
	}

	void ProcessEvent(const SDL_Event& e) {
		if (e.type == SDL_KEYDOWN) {
			if (e.key.repeat == 0) {
				key_downs[e.key.keysym.sym] = true;
			}
		}

		if (e.type == SDL_KEYUP) {
			if (e.key.repeat == 0) {
				key_ups[e.key.keysym.sym] = true;
			}
		}

		if (e.type == SDL_MOUSEWHEEL) {
			mouse_wheel_y = static_cast<float>(e.wheel.y);
		}
		else {
			mouse_wheel_y = 0.0f;
		}
	}

	bool GetKey(SDL_Scancode scancode) {
		if (keyboard_state) {
			return keyboard_state[scancode] != 0;
		}
		return false;
	}

	bool GetKeyDown(SDL_Keycode keycode) {
		auto it = key_downs.find(keycode);
		if (it != key_downs.end()) {
			return it->second;
		}
		return false;
	}

	bool GetKeyUp(SDL_Keycode keycode) {
		auto it = key_ups.find(keycode);
		if (it != key_ups.end()) {
			return it->second;
		}
		return false;
	}

	float GetMouseWheel() {
		return mouse_wheel_y;
	}
}
