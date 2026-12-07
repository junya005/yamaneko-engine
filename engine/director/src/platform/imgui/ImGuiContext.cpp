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

/// @file ImGuiContext.cpp
/// ImGuiの機能をラップしたクラスの実装。

#pragma once

#include "yamaneko/director/platform/imgui/ImGuiContext.h"
#include <SDL2/SDL.h>
#include <imgui_impl_sdl2.h>
#include <imgui_impl_opengl3.h>

namespace yamaneko_engine::director::ImGuiContext {
	bool Initialize(void* window_handle, void* gl_context) {
		// ImGuiの初期化
		IMGUI_CHECKVERSION();
		ImGui::CreateContext();
		ImGuiIO& io = ImGui::GetIO();
		io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

		// ImGuiバックエンドの初期化
		SDL_Window* window = static_cast<SDL_Window*>(window_handle);
		if (!window) {
			return false;
		}

		ImGui_ImplSDL2_InitForOpenGL(window, gl_context);
		ImGui_ImplOpenGL3_Init("#version 150");
		return true;
	}

	void Shutdown() {
		// ImGuiの終了処理
		ImGui_ImplOpenGL3_Shutdown();
		ImGui_ImplSDL2_Shutdown();
		ImGui::DestroyContext();
	}

	void BeginFrame() {
		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplSDL2_NewFrame();
		ImGui::NewFrame();
	}

	void EndFrame() {
		ImGui::Render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
	}

	void ProcessEvent(const SDL_Event& e) {
		ImGui_ImplSDL2_ProcessEvent(&e);
	}
}
