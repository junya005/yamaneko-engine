#pragma once

#include <imgui.h>
#include "yamaneko/core/main/EntryPoint.h"
#include "yamaneko/director/scene/SceneManager.h"
#include "MainScene.h"
#include "TitleScene.h"
#include "yamaneko/core/debug/Log.h"
#include "yamaneko/director/Director.h"

using namespace yamaneko_engine;
using namespace yamaneko_engine::director;

class GameApp : public Application {
public:
    GameApp() : Application() {
		director_ = std::make_unique<Director>();
	}

    void OnInitialize(Config::EngineConfigData& config) override {
		// 初期シーンと使用シーンの追加はここで行う
		auto* scene_manager = SceneManager::GetInstance();
		scene_manager->AddScene(std::make_unique<TitleScene>());
		scene_manager->AddScene(std::make_unique<MainScene>());
		scene_manager->ChangeScene("TitleScene");
		LOG_INFO("GameApp", "Scenes initialized.");
	}

	void OnConfigureExecutionPipline(ExecutionPipline& execution_pipline) override {
		// Application側の実行パイプライン登録はここで行う
		director_->AttachToExecutionPipline(execution_pipline);
	}

	void OnShutdown() override {

	}

private:
	std::unique_ptr<Director> director_ = nullptr;
};
