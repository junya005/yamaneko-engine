#pragma once

#include <vector>
#include <memory>
#include <imgui.h>
#include <SDL2/SDL.h>
#include <array>
#include "yamaneko/director/scene/Scene.h"
#include "yamaneko/core/physics/Collision.h"
#include "yamaneko/director/platform/sdl/Window.h"
#include "yamaneko/director/platform/sdl/Input.h"
#include "yamaneko/core/math/Random.h"
#include "yamaneko/director/rhi/RHI.h"
#include "yamaneko/director/scene/module/Camera.h"
#include "yamaneko/director/renderer/3d/PrimitiveMesh.h"
#include "yamaneko/director/scene/SceneManager.h"
#include "MainScene.h"
#include "yamaneko/core/debug/Log.h"

using namespace yamaneko_engine;
using namespace yamaneko_engine::director;

class TitleScene : public Scene {
public:
	TitleScene() : Scene("TitleScene") {
		
	}
	
	void OnEnter() override {
		auto camera = std::make_unique<GameObject>("Camera", "");
		camera->AddModule<Camera>();
		AddGameObject(std::move(camera));

		GameObject* cameraObject = GetAllGameObjectsByTag("Camera")[0];
		if(cameraObject) {
			Camera* cameraModule = cameraObject->GetModule<Camera>();
			if(cameraModule) {
				LOG_INFO("TitleScene", "Camera module found.");
			}
		}
	}

	void OnExit() override {
		
	}

	void OnUpdate(float deltaTime) override {
		if(Input::GetKeyDown(SDLK_SPACE)) {
			LOG_INFO("TitleScene", "Space key pressed. Changing to MainScene.");
			SceneManager::ChangeScene("MainScene");
		}
	}

	void OnRender() override {

	}

	void OnUIRender() override {
		ImGuiWindowFlags canvas_flags_ = ImGuiWindowFlags_NoTitleBar
			| ImGuiWindowFlags_NoResize
			| ImGuiWindowFlags_NoMove
			| ImGuiWindowFlags_NoScrollbar
			| ImGuiWindowFlags_NoBackground
			| ImGuiWindowFlags_NoCollapse
			| ImGuiWindowFlags_NoNav
			| ImGuiWindowFlags_NoInputs;

		if(ImGui::Begin("Title Scene", nullptr, canvas_flags_)) {
			ImGui::Text("Welcome to the Title Scene!\nPress space key to continue...");
		}
		ImGui::End();
	}
};
