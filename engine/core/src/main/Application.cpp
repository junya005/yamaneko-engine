/// <file>Application.cpp</file>
/// <summary>
/// アプリケーションのエントリーポイントおよびライフサイクル管理を提供するクラスの実装。
/// </summary>
/// <remarks>
/// Copyright (c) 2026 junya005
///
/// https://github.com/junya005/yamaneko-engine
/// </remarks>

#include "yamaneko/core/main/Application.h"
#include "yamaneko/core/Debug/Log.h"
#include "yamaneko/core/time/Time.h"

namespace yamaneko_engine {
	struct Application::Impl {
		Time time_;
		ExecutionPipline execution_pipline_;
		Config::EngineConfigData* config_ = nullptr;
		bool is_initialized_ = false;
		inline static Application* instance_ = nullptr;
	};

	Application::Application() : impl_(std::make_unique<Impl>()) 
	{
		Impl::instance_ = this;
	}

	Application::~Application() { Impl::instance_ = nullptr; }

	/* ゲッター・セッター */
	Application* Application::Get() { return Impl::instance_; }
	ExecutionPipline& Application::GetExecutionPipline() { return impl_->execution_pipline_; }
	Time& Application::GetTime() { return impl_->time_; }
	Config::EngineConfigData& Application::GetConfig() { return *impl_->config_; }

	bool Application::Initialize() {
		auto& execution_pipline = impl_->execution_pipline_;

		// 基盤システムの初期化タスクを登録
		execution_pipline.RegisterTask(ExecutionPhase::Initialize, "Core::Initialize", 100, 
			[this](float delta_time) {
				// エディター設定の読み込み（無ければConfig::Get時に新規作成）
				if(!Config::Load("settings/engine_config.ini")) {
					Config::Set(Config::EngineConfigData());
				}
				impl_->config_ = &Config::Get();

				Log::Initialize();
				impl_->time_.Reset();
			}
		);

		// コアに依存するシステムの初期化タスクを登録
		OnConfigureExecutionPipline(execution_pipline);

		// ユーザー記述アプリケーション初期化タスクを登録
		execution_pipline.RegisterTask(ExecutionPhase::Initialize, "Core::UserAppInitialize", 300, 
			[this](float) {
				OnInitialize(*impl_->config_);
			}
		);

		// シャットダウン時のタスク登録
		execution_pipline.RegisterTask(ExecutionPhase::Shutdown, "Core::UserAppShutdown", 100, 
			[this](float) {
				OnShutdown();
			}
		);

		execution_pipline.RegisterTask(ExecutionPhase::Shutdown, "Core::Shutdown", 200, 
			[this](float) {
				Log::Shutdown();
			}
		);

		// 初期化フェーズを実行
		execution_pipline.ExecutePhase(ExecutionPhase::Initialize);
		impl_->is_initialized_ = execution_pipline.IsRunning();
		return true;
	}

	void Application::Step() {
		impl_->time_.Update();
		impl_->execution_pipline_.Step(impl_->time_.GetDeltaTime());
	}

	void Application::Run() {
		if(impl_->is_initialized_ == false) {
			LOG_ERROR("Application", "Application is not initialized.");
			return;
		}

		// メインループ
		while (impl_->execution_pipline_.IsRunning()) {
			Step();
		}
	}

	void Application::Shutdown() {
		impl_->execution_pipline_.ExecutePhase(ExecutionPhase::Shutdown);
		impl_->is_initialized_ = false;
	}
}