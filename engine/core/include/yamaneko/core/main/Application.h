/// <file>Application.h</file>
/// <summary>
/// アプリケーションのエントリーポイントおよびライフサイクル管理を提供するクラスの宣言。
/// </summary>
/// <remarks>
/// Copyright (c) 2026 junya005
///
/// https://github.com/junya005/yamaneko-engine
/// </remarks>

#pragma once

#include <vector>
#include <memory>
#include "yamaneko/core/config/Config.h"
#include "yamaneko/core/main/ExecutionPipline.h"

namespace yamaneko_engine {
	class Application {
	public:
		Application();
		~Application();

		// コピーコンストラクタとコピー代入演算子を削除して、インスタンスのコピーを禁止します。
		Application(const Application&) = delete;
		Application& operator=(const Application&) = delete;

		bool Initialize();
		void Run();
		void Step();	// 外部でループを制御する時用に1フレームだけ進める関数を用意しておく
		void Shutdown();

		ExecutionPipline& GetExecutionPipline();
		Time& GetTime();
		Config::EngineConfigData& GetConfig();

		static Application* Get();

	protected:
		virtual void OnConfigureExecutionPipline(ExecutionPipline& execution_pipline) {};

		virtual void OnInitialize(Config::EngineConfigData& config) {};
		virtual void OnShutdown() = 0;

	private:
		struct Impl;
		std::unique_ptr<Impl> impl_;
	};

	Application* CreateApplication();
}
