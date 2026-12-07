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

/// @file SDLRenderSurface.h
/// SDLを使用したウィンドウ描画APIの実装クラスの宣言。

#pragma once
#include "yamaneko/director/window/IRenderSurface.h"
#include <SDL2/SDL.h>
#include <string>

namespace yamaneko_engine::director {
	class SDLRenderSurface : public IRenderSurface {
	public:
		SDLRenderSurface() = default;
		~SDLRenderSurface() override;

		SDLRenderSurface(const SDLRenderSurface&) = delete;
		SDLRenderSurface& operator=(const SDLRenderSurface&) = delete;

		bool Create(const std::string& title, int width, int height, Uint32 flags);

		virtual void SetTitle(const std::string& title) override;
		virtual void SetSize(int width, int height) override;
		virtual void SetFullScreen(bool fullscreen) override;
		virtual bool IsFullScreen() override;

		virtual int GetWidth() override { return width_; }
		virtual int GetHeight() override { return height_; }
		virtual int GetWidthCenter() override { return width_ / 2; }
		virtual int GetHeightCenter() override { return height_ / 2; }

		virtual void* GetNativeHandle() const override;
		virtual void* CreateGraphicsContext() override;
		virtual void DestroyGraphicsContext(void* context) override;
		virtual void MakeContextCurrent(void* context) override;
		virtual void SetVSync(bool enabled) override;
		virtual void SwapBuffers() override;

		virtual bool PollEvent() override;

	private:
		SDL_Window* window_ = nullptr;
		int width_ = 0;
		int height_ = 0;
		bool sdl_video_initialized_ = false;
	};
}

