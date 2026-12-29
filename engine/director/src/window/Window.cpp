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

/// @file Window.cpp
/// ウィンドウ操作に関する関数の実装。

#include "yamaneko/director/window/Window.h"
#include "yamaneko/core/debug/Log.h"
#include "../platform/sdl/SDLRenderSurface.h"	// 非公開のため相対パスで

namespace yamaneko_engine::director
{
	struct Window::Impl {
		std::unique_ptr<IRenderSurface> render_surface_;
		inline static Window* active_instance_ = nullptr;
	};

	Window::Window(
		std::string& title, 
		int width, 
		int height, 
		uint32_t flags
	) : 
		impl_(std::make_unique<Impl>()) 
	{
		std::unique_ptr<SDLRenderSurface> sdl_render_surface = std::make_unique<SDLRenderSurface>();
		if (!sdl_render_surface->Create(title, width, height, flags)) {
			LOG_ERROR("Window", "Failed to create render surface.");
			sdl_render_surface.reset();
		}

		impl_->render_surface_ = std::move(sdl_render_surface);
		Impl::active_instance_ = this;
	}

	Window::Window(std::unique_ptr<IRenderSurface> render_surface) : impl_(std::make_unique<Impl>()) {
		impl_->render_surface_ = std::move(render_surface);
		Impl::active_instance_ = this;
	}

	Window::~Window() {
		impl_->render_surface_.reset();
		if (Impl::active_instance_ == this) {
			Impl::active_instance_ = nullptr;
		}
	}

	bool Window::IsValid() const {
		return impl_->render_surface_ != nullptr;
	}

	void Window::SetRenderSurface(std::unique_ptr<IRenderSurface> surface) {
		impl_->render_surface_ = std::move(surface);
	}

	IRenderSurface* Window::GetRenderSurface() {
		if (Impl::active_instance_) {
			return Impl::active_instance_->impl_->render_surface_.get();
		}
		return nullptr;
	}

	void Window::SetTitle(const std::string& title) {
		if (Impl::active_instance_ && Impl::active_instance_->impl_->render_surface_) {
			Impl::active_instance_->impl_->render_surface_->SetTitle(title);
		}
	}

	void Window::SetSize(int width, int height) {
		if (Impl::active_instance_ && Impl::active_instance_->impl_->render_surface_) {
			Impl::active_instance_->impl_->render_surface_->SetSize(width, height);
		}
	}

	void Window::SetFullScreen(bool fullscreen) {
		if (Impl::active_instance_ && Impl::active_instance_->impl_->render_surface_) {
			Impl::active_instance_->impl_->render_surface_->SetFullScreen(fullscreen);
		}
	}

	void Window::ToggleFullScreen() {
		if (Impl::active_instance_ && Impl::active_instance_->impl_->render_surface_) {
			Impl::active_instance_->impl_->render_surface_->SetFullScreen(!Impl::active_instance_->impl_->render_surface_->IsFullScreen());
		}
	}

	bool Window::IsFullScreen() {
		if (Impl::active_instance_ && Impl::active_instance_->impl_->render_surface_) {
			return Impl::active_instance_->impl_->render_surface_->IsFullScreen();
		}
		return false;
	}

	int Window::GetWidth() {
		if (Impl::active_instance_ && Impl::active_instance_->impl_->render_surface_) {
			return Impl::active_instance_->impl_->render_surface_->GetWidth();
		}
		return 0;
	}

	int Window::GetHeight() {
		if (Impl::active_instance_ && Impl::active_instance_->impl_->render_surface_) {
			return Impl::active_instance_->impl_->render_surface_->GetHeight();
		}
		return 0;
	}

	int Window::GetWidthCenter() {
		if (Impl::active_instance_ && Impl::active_instance_->impl_->render_surface_) {
			return Impl::active_instance_->impl_->render_surface_->GetWidthCenter();
		}
		return 0;
	}

	int Window::GetHeightCenter() {
		if (Impl::active_instance_ && Impl::active_instance_->impl_->render_surface_) {
			return Impl::active_instance_->impl_->render_surface_->GetHeightCenter();
		}
		return 0;
	}

	void* Window::GetNativeHandle() {
		if (Impl::active_instance_ && Impl::active_instance_->impl_->render_surface_) {
			return Impl::active_instance_->impl_->render_surface_->GetNativeHandle();
		}
		return nullptr;
	}

	Window* Window::Get() {
		return Impl::active_instance_;
	}
}