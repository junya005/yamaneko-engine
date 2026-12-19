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

/// @file Application.h
/// アプリケーションのエントリーポイントおよびライフサイクル管理を提供するクラスの宣言。

#pragma once

#include <vector>
#include <memory>
#include "yamaneko/core/config/Config.h"
#include "yamaneko/core/main/ExecutionPipline.h"
#include "yamaneko/core/data/DataRepository.h"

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
		DataRepository& GetDataRepository();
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
