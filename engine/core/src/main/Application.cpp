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

/// @file Application.cpp
/// アプリケーションのエントリーポイントおよびライフサイクル管理を提供するクラスの実装。

#include "yamaneko/core/main/Application.h"
#include "yamaneko/core/Debug/Log.h"
#include "yamaneko/core/time/Time.h"
#include <sodium.h>

namespace yamaneko_engine {
	struct Application::Impl {
		Time time_;
		ExecutionPipline execution_pipline_;
		DataRepository data_repository_;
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
	DataRepository& Application::GetDataRepository() { return impl_->data_repository_; }
	ExecutionPipline& Application::GetExecutionPipline() { return impl_->execution_pipline_; }
	Time& Application::GetTime() { return impl_->time_; }
	Config::EngineConfigData& Application::GetConfig() { return *impl_->config_; }

	bool Application::Initialize() {
		auto& execution_pipline = impl_->execution_pipline_;

		// データリポジトリにフェーズ変更通知を登録
		execution_pipline.RegisterPhaseChangedCallback([this](ExecutionPhase phase) {
			impl_->data_repository_.OnPhaseChanged(phase);
		});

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

				sodium_init();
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