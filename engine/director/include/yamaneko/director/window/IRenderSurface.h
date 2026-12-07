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

/// @file IRenderSurface.h
/// ウィンドウ描画APIを差し替えるためのインターフェースの宣言。

#pragma once

#include <string>

namespace yamaneko_engine::director {
	class IRenderSurface {
	public:
		virtual ~IRenderSurface() = default;
		
		// ウィンドウ・サーフェス操作API
		virtual void SetTitle(const std::string& title) = 0;
		virtual void SetSize(int width, int height) = 0;
		virtual void SetFullScreen(bool fullscreen) = 0;
		virtual bool IsFullScreen() = 0;

		virtual int GetWidth() = 0;
		virtual int GetHeight() = 0;
		virtual int GetWidthCenter() = 0;
		virtual int GetHeightCenter() = 0;

		// グラフィックAPI向けAPI
		virtual void* GetNativeHandle() const = 0;
		virtual void* CreateGraphicsContext() = 0;
		virtual void DestroyGraphicsContext(void* context) = 0;
		virtual void MakeContextCurrent(void* context) = 0;
		virtual void SetVSync(bool enabled) = 0;
		virtual void SwapBuffers() = 0;

		// イベント処理API
		virtual bool PollEvent() = 0;
	};
}
