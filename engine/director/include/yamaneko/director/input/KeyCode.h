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

/// @file KeyCode.h
/// デバイス入力コードの定義。

#pragma once
#include <cstdint>

// HID Usage Tables 1.7に基づいて、必要な各デバイスのコードを定義する
// 参考：https://usb.org/document-library/hid-usage-tables-17

// Keyboard/Keypad Page (0x07) 
enum class KeyCode : uint16_t {
	Unknown = 0x00, // KeyCodeの初期化時に有効キーが指定されないように残しておく

	// アルファベット
	A = 0x04, 
	B = 0x05, 
	C = 0x06,
	D = 0x07, 
	E = 0x08, 
	F = 0x09, 
	G = 0x0A, 
	H = 0x0B, 
	I = 0x0C, 
	J = 0x0D, 
	K = 0x0E, 
	L = 0x0F, 
	M = 0x10, 
	N = 0x11, 
	O = 0x12, 
	P = 0x13, 
	Q = 0x14, 
	R = 0x15, 
	S = 0x16, 
	T = 0x17, 
	U = 0x18, 
	V = 0x19, 
	W = 0x1A, 
	X = 0x1B, 
	Y = 0x1C, 
	Z = 0x1D,

	// 数字 
	Num1 = 0x1E, 
	Num2 = 0x1F, 
	Num3 = 0x20, 
	Num4 = 0x21, 
	Num5 = 0x22, 
	Num6 = 0x23, 
	Num7 = 0x24, 
	Num8 = 0x25, 
	Num9 = 0x26,
	Num0 = 0x27,

	// 制御キー
	Enter = 0x28,
	Escape = 0x29,
	Backspace = 0x2A,
	Tab = 0x2B,
	SpaceBar = 0x2C,

	// 記号キー
	Minus = 0x2D,
	Equal = 0x2E,
	LeftBracket = 0x2F,
	RightBracket = 0x30,
	Backslash = 0x31,
	NonUSHash = 0x32,
	Semicolon = 0x33,
	Apostrophe = 0x34,
	Grave = 0x35,
	Comma = 0x36,
	Period = 0x37,
	Slash = 0x38,

	// Caps LockはOS側に影響するキーのため、ここには定義しない

	// ファンクションキー
	F1 = 0x3A,
	F2 = 0x3B,
	F3 = 0x3C,
	F4 = 0x3D,
	F5 = 0x3E,
	F6 = 0x3F,
	F7 = 0x40,
	F8 = 0x41,
	F9 = 0x42,
	F10 = 0x43,
	F11 = 0x44,
	F12 = 0x45,

	// Print Screen, Scroll Lock, PauseはOS側に影響するキーのため、ここには定義しない
	
	// ナビゲーションキー
	Insert = 0x49,
	Home = 0x4A,
	PageUp = 0x4B,
	DeleteForward = 0x4C,
	End = 0x4D,
	PageDown = 0x4E,

	// 矢印キー
	ArrowRight = 0x4F,
	ArrowLeft = 0x50,
	ArrowDown = 0x51,
	ArrowUp = 0x52,

	// NumLockはOS側に影響するキーのため、ここには定義しない

	// テンキー
	NumPadSlash = 0x54,
	NumPadAsterisk = 0x55,
	NumPadMinus = 0x56,
	NumPadPlus = 0x57,
	NumPadEnter = 0x58,
	NumPad1 = 0x59,
	NumPad2 = 0x5A,
	NumPad3 = 0x5B,
	NumPad4 = 0x5C,
	NumPad5 = 0x5D,
	NumPad6 = 0x5E,
	NumPad7 = 0x5F,
	NumPad8 = 0x60,
	NumPad9 = 0x61,
	NumPad0 = 0x62,
	NumPadPeriod = 0x63,

	// 0x64～0xDDは使用頻度の低い特殊なキーのため、ここには定義しない

	// 制御キー
	LeftControl = 0xE0,
	LeftShift = 0xE1,
	LeftAlt = 0xE2,
	
	// LeftGUIはOS側に影響するキーのため、ここには定義しない
	
	RightControl = 0xE4,
	RightShift = 0xE5,
	RightAlt = 0xE6,

	// RightGUIはOS側に影響するキーのため、ここには定義しない
};

// USB HIDの標準仕様に収まる「256」で固定
// →SDL_SCANCODE_MAXは512まで定義されているため、範囲外アクセスを防ぐために512に変更
inline constexpr size_t kMaxKeyCodes = 512;

// APIによってはマウスボタンのコードが異なる場合があるため、ここでは独自に定義する
enum class MouseButton : uint8_t {
	Unknown = 0,
	Left,
	Middle,
	Right,
	X1,
	X2,
};

inline constexpr size_t kMaxMouseButtons = static_cast<size_t>(MouseButton::X2) + 1;
