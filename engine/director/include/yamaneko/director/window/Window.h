/// <file>Window.h</file>
/// <summary>
/// ウィンドウ操作に関する関数の宣言。
/// </summary>
/// <remarks>
/// Copyright (c) 2026 junya005
///
/// https://github.com/junya005/yamaneko-engine
/// </remarks>

#pragma once
#include "yamaneko/director/window/IRenderSurface.h"
#include <SDL2/SDL.h>
#include <string>
#include <memory>

namespace yamaneko_engine::director
{
	class Window {
	public:
		enum WindowFlags : Uint32 {
			None		= 0,
			OpenGL		= 1 << 0,	// 00000001
			FullScreen	= 1 << 1,	// 00000010
			Resizable	= 1 << 2,	// 00000100
			Hidden		= 1 << 3	// 00001000
		};

		Window(std::string& title, int width, int height, uint32_t flags = WindowFlags::OpenGL);
		explicit Window(std::unique_ptr<IRenderSurface> render_surface);	// IRenderSurfaceを作成してから初期化する場合に使用
		~Window();

		Window(const Window&) = delete;
		Window& operator=(const Window&) = delete;

		bool IsValid() const;

		void SetRenderSurface(std::unique_ptr<IRenderSurface> surface);

		static IRenderSurface* GetRenderSurface();
		static void SetTitle(const std::string& title);
		static void SetSize(int width, int height);
		static void SetFullScreen(bool fullscreen);
		static void ToggleFullScreen();
		static bool IsFullScreen();

		static int GetWidth();
		static int GetHeight();
		static int GetWidthCenter();
		static int GetHeightCenter();
		static void* GetNativeHandle();

		static Window* Get();

	private:
		struct Impl;
		std::unique_ptr<Impl> impl_;
	};
}
