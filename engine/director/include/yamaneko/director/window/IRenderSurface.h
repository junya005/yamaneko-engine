/// <file>IRenderSurface.h</file>
/// <summary>
/// ウィンドウ描画APIを差し替えるためのインターフェースの宣言。
/// </summary>
/// <remarks>
/// Copyright (c) 2026 junya005
///
/// https://github.com/junya005/yamaneko-engine
/// </remarks>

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
