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
#include "yamaneko/core/time/Time.h"
#include "yamaneko/core/math/Transform.h"

using namespace yamaneko_engine;
using namespace yamaneko_engine::director;

class MainScene : public Scene {
public:
	MainScene() : Scene("MainScene") {

	}
	
	void OnEnter() override {
		RHIDevice* device = RHI::GetDevice();
		shader_ = device->CreateShader(
			"assets/shader/simple_vertex_shader.glsl", 
			"assets/shader/simple_fragment_shader.glsl"
		);

		auto camera = std::make_unique<GameObject>("Camera", "", shader_);
		camera->AddModule<Camera>();
		camera->transform.position = Vector3(0.0f, 0.0f, 10.0f);
		AddGameObject(std::move(camera));
	}

	void OnExit() override {
	
	}

	void OnUpdate(float deltaTime) override {

	}

	void OnRender() override {
		RHIDevice* device = RHI::GetDevice();

		yamaneko_engine::Transform cube_transform;
		cube_transform.position = Vector3(0.0f, 0.0f, 0.0f);
		cube_transform.rotation = Vector3(0.0f, Application::Get()->GetTime().GetTotalTime() * 0.5f, 0.0f);

		std::vector<Vertex> vertices;
		std::vector<unsigned int> indices;
		PrimitiveMesh::GenerateCube(vertices, indices);

		auto command_list = device->GetCommandList();
		command_list->SetVertexBuffer(device->CreateVertexBuffer(vertices.size() * sizeof(Vertex), vertices.data()));
		command_list->SetIndexBuffer(device->CreateIndexBuffer(indices.size() * sizeof(unsigned int), indices.data()));

		shader_->SetMat4("model", cube_transform.GetModelMatrix());
		shader_->SetMat4("view", ViewInfo::current->GetViewMatrix());
		shader_->SetMat4("projection", ViewInfo::current->GetProjectionMatrix());

		static RHITexture* white_texture = nullptr;
		if (white_texture == nullptr) {
			static const std::array<unsigned char, 4> white_pixel = { 255, 255, 255, 255 };
			white_texture = device->CreateTexture2D(1, 1, TextureType::Diffuse, white_pixel.data());
		}
		shader_->SetSampler2D("texture_diffuse1", 0);
		device->GetCommandList()->SetTexture(0, white_texture);

		shader_->SetVec4("color", 0.0f, 1.0f, 0.0f, 1.0f);

		command_list->SetShader(shader_);
		command_list->DrawIndexed(indices.size());
	}

	void OnUIRender() override {

	}

private:
	RHIShader* shader_;

};
