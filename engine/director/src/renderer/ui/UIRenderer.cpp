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

/// @file UIRenderer.cpp
/// UI描画機能を提供するクラスの実装。

#pragma once

#include "yamaneko/director/platform/imgui/ImGuiContext.h"
#include "yamaneko/director/rhi/RHIDevice.h"
#include "yamaneko/director/rhi/backend/opengl/GLDevice.h"
#include "yamaneko/director/window/Window.h"

namespace yamaneko_engine::director {
	class UIRenderer {
	public:
		static bool Initialize(RHIDevice& device) {
			GLDevice* gl_device = dynamic_cast<GLDevice*>(&device);
			if (!gl_device) {
				SDL_Log("UIRenderer::Initialize: Failed to cast RHIDevice to GLDevice.");
				return false;
			}
			return ImGuiContext::Initialize(Window::GetNativeHandle(), gl_device->GetContext());
		}

		static void BeginRender() {
			ImGuiContext::BeginFrame();
		}

		static void EndRender() {
			ImGuiContext::EndFrame();
		}

		static void Shutdown() {
			ImGuiContext::Shutdown();
		}
	};
}
