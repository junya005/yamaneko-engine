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

/// @file Director.cpp
/// エンジンのディレクション機能のエントリー処理を登録するクラスの宣言。

#include "yamaneko/director/Director.h"
#include "yamaneko/core/main/Application.h"
#include "yamaneko/core/main/ExecutionPipline.h"
#include "yamaneko/director/window/Window.h"
#include "yamaneko/director/rhi/RHI.h"
#include "yamaneko/director/rhi/RHIDevice.h"
#include "yamaneko/director/rhi/backend/opengl/GLDevice.h"
#include "yamaneko/director/platform/imgui/ImGuiContext.h"
#include "yamaneko/director/input/Input.h"
#include "yamaneko/director/scene/SceneManager.h"
#include "yamaneko/core/debug/Log.h"

namespace yamaneko_engine::director {
	struct Director::Impl {
		std::unique_ptr<Window> window_;
		std::unique_ptr<Input> input_;
		std::unique_ptr<SceneManager> scene_manager_;

		/// @brief ディレクターシステムのAPI初期化を行う
		/// @return 初期化成功ならtrue、失敗ならfalse
		bool InitializeDirector() {
			Config::EngineConfigData& config = Application::Get()->GetConfig();

			// ウィンドウの初期化（Window::WindowFlags を使う）
			uint32_t window_flags = Window::WindowFlags::OpenGL;
			if (config.window.full_screen) {
				window_flags |= Window::WindowFlags::FullScreen;
			}

			// ウィンドウの初期化
			window_ = std::make_unique<Window>(
				config.window.title,
				config.window.width, 
				config.window.height, 
				window_flags
			);

			if(!window_ || !window_->IsValid()) {
				LOG_ERROR("Director", "Failed to initialize window.");
				return false;
			}

			// RHIデバイスを用いて描画APIを初期化（後のマルチバックエンド対応では環境変数を用いて使用するAPIを切り替える）
			RHIDeviceDesc desc{
				4, 
				5,
				false,
				config.window.vsync
			};

			RHI::Initialize(std::make_unique<GLDevice>(desc));
			

			if(!RHI::GetDevice()->Initialize(Window::GetNativeHandle())) {
				LOG_ERROR("Director", "Failed to initialize RHI device.");
				return false;
			}

			GLDevice* gl_device = static_cast<GLDevice*>(RHI::GetDevice());
			if(!ImGuiContext::Initialize(Window::GetNativeHandle(), gl_device->GetContext())) {
				LOG_ERROR("Director", "Failed to initialize ImGui context.");
				return false;
			}

			// サブシステムの初期化
			input_ = std::make_unique<Input>();
			scene_manager_ = std::make_unique<SceneManager>(nullptr);

			LOG_INFO("Director", "Director initialized successfully.");
			return true;
		}

		void UpdateFrame(float delta_time) {
			scene_manager_->Update(delta_time);
		}

		/// @brief 1フレーム分の描画処理を実行します。コマンドリストの初期化、3Dシーン描画、ImGuiのUI描画を順に行います。
		void RenderFrame() {
			auto* cmd = RHI::GetCommandList();
			cmd->Clear(0.1f, 0.12f, 0.15f, 1.0f);
			cmd->SetDepthTest(true);

			// 3Dシーン描画
			scene_manager_->Render();

			// ImGui UI描画
			ImGuiContext::BeginFrame();
			scene_manager_->OnUIRender();
			ImGuiContext::EndFrame();
		}

		/// @brief 現在のフレームを画面に表示します。
		void PresentFrame() {
			RHI::GetDevice()->Present();
		}

		/// @brief 初期化した順と逆順で終了処理を順に実行して、ディレクターを終了します。
		void ShutdownDirector() {
			scene_manager_.reset();		// シーンマネージャーはRAIIで、ここで終了処理が行われる
			ImGuiContext::Shutdown();
		}
	};

	Director::Director() : impl_(std::make_unique<Impl>()) {}
	Director::~Director() = default;

	void Director::AttachToExecutionPipline(ExecutionPipline& execution_pipline) {
		// ディレクターシステムの初期化タスクを登録
		execution_pipline.RegisterTask(ExecutionPhase::Initialize, "Director::Initialize", 200, 
			[this](float) {
				if(!impl_->InitializeDirector()) {
					SDL_Log("Failed to initialize Director.");
					Application::Get()->GetExecutionPipline().RequestShutdown();
				}
			}
		);

		// ディレクターシステムのフレーム処理タスクを登録
		// フレーム開始
		execution_pipline.RegisterTask(ExecutionPhase::BeginFrame, "Director::PollEvents", 0, 
			[this](float) {
				impl_->input_->BeginFrame();
				auto* render_surface = Window::GetRenderSurface();
				if (!render_surface || !render_surface->PollEvent()) {
					Application::Get()->GetExecutionPipline().RequestShutdown();
				}
			}
		);

		// シーンの更新（フレーム更新）
		execution_pipline.RegisterTask(ExecutionPhase::LateUpdate, "Director::UpdateScene", 0, 
			[this](float delta_time) {
				impl_->UpdateFrame(delta_time);
			}
		);

		// フレーム描画
		execution_pipline.RegisterTask(ExecutionPhase::Render, "Director::RenderFrame", 0, 
			[this](float) {
				impl_->RenderFrame();
			}
		);

		// スワップバッファの実行
		execution_pipline.RegisterTask(ExecutionPhase::Present, "Director::PresentFrame", 0, 
			[this](float) {
				impl_->PresentFrame();
			}
		);

		// ディレクターシステムのシャットダウンタスクを登録
		execution_pipline.RegisterTask(ExecutionPhase::Shutdown, "Director::Shutdown", 200, 
			[this](float) {
				impl_->ShutdownDirector();
			}
		);
	}
}
