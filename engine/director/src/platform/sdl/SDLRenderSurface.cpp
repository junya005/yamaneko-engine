/// <file>SDLRenderSurface.cpp</file>
/// <summary>
/// SDLを用いたWindow描画APIを提供するクラスの実装。
/// </summary>
/// <remarks>
/// Copyright (c) 2026 junya005
/// 
/// https://github.com/junya005/yamaneko-engine
/// </remarks>

#include "SDLRenderSurface.h"
#include "yamaneko/core/debug/Log.h"
#include "yamaneko/director/window/Window.h"
#include "yamaneko/director/platform/imgui/ImGuiContext.h"
#include "yamaneko/director/platform/sdl/Input.h"

namespace yamaneko_engine::director {
	SDLRenderSurface::~SDLRenderSurface() {
		if (window_) {
			SDL_DestroyWindow(window_);
			window_ = nullptr;
		}
	}

	bool SDLRenderSurface::Create(const std::string& title, int width, int height, Uint32 flags) {
		SDL_SetMainReady();

		// SDLのビデオサブシステムを初期化
		if(SDL_InitSubSystem(SDL_INIT_VIDEO | SDL_INIT_EVENTS) != 0) {
			LOG_ERROR("SDLRenderSurface", "Failed to initialize SDL video subsystem: %s", SDL_GetError());
			return false;
		}
		sdl_video_initialized_ = true;

		// SDL用フラグの組み立て
		Uint32 sdl_flags = 0;
		if (flags & Window::WindowFlags::OpenGL)		sdl_flags |= SDL_WINDOW_OPENGL;
		if (flags & Window::WindowFlags::FullScreen)	sdl_flags |= SDL_WINDOW_FULLSCREEN_DESKTOP;
		if (flags & Window::WindowFlags::Resizable)		sdl_flags |= SDL_WINDOW_RESIZABLE;
		if (flags & Window::WindowFlags::Hidden)		sdl_flags |= SDL_WINDOW_HIDDEN;

		width_ = width;
		height_ = height;

		// ウィンドウ作成
		window_ = SDL_CreateWindow(
			title.c_str(),
			SDL_WINDOWPOS_CENTERED,
			SDL_WINDOWPOS_CENTERED,
			width_,
			height_,
			sdl_flags
		);

		if (!window_) {
			LOG_ERROR("SDLRenderSurface", "Failed to create window: %s", SDL_GetError());
			return false;
		}

		return true;
	}

	void SDLRenderSurface::SetTitle(const std::string& title) {
		if (!window_) return;
		SDL_SetWindowTitle(window_, title.c_str());
	}

	void SDLRenderSurface::SetSize(int w, int h) {
		if (!window_) return;
		width_ = w;
		height_ = h;
		SDL_SetWindowSize(window_, width_, height_);
	}

	void SDLRenderSurface::SetFullScreen(bool fullscreen) {
		if (!window_) return;
		Uint32 flags = fullscreen ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0;
		SDL_SetWindowFullscreen(window_, flags);
	}

	bool SDLRenderSurface::IsFullScreen() {
		if (!window_) return false;
		Uint32 flags = SDL_GetWindowFlags(window_);
		return (flags & (SDL_WINDOW_FULLSCREEN | SDL_WINDOW_FULLSCREEN_DESKTOP)) != 0;
	}

	void* SDLRenderSurface::GetNativeHandle() const {
		return window_;
	}

	void* SDLRenderSurface::CreateGraphicsContext() {
		// OpenGLコンテキストを作成
		SDL_GLContext context = SDL_GL_CreateContext(window_);
		if (!context) {
			SDL_Log("Failed to create OpenGL context: %s", SDL_GetError());
			return nullptr;
		}
		return context;
	}

	void SDLRenderSurface::DestroyGraphicsContext(void* context) {
		if (context) {
			SDL_GL_DeleteContext(static_cast<SDL_GLContext>(context));
		}
	}

	void SDLRenderSurface::MakeContextCurrent(void* context) {
		if (context) {
			SDL_GL_MakeCurrent(window_, static_cast<SDL_GLContext>(context));
		}
	}

	void SDLRenderSurface::SetVSync(bool enabled) {
		SDL_GL_SetSwapInterval(enabled ? 1 : 0);
	}

	void SDLRenderSurface::SwapBuffers() {
		SDL_GL_SwapWindow(window_);
	}

	bool SDLRenderSurface::PollEvent() {
		Input::BeginFrame();
			
		SDL_Event e;
		while (SDL_PollEvent(&e)) {
			if (e.type == SDL_QUIT) {
				return false;
			}

			ImGuiContext::ProcessEvent(e);
			Input::ProcessEvent(e);
		}
		return true;
	}
}
