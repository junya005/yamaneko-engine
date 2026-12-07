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

/// @file RHICommandList.h
/// コマンドリストに関するクラスの定義。

#pragma once

#include "RHIBuffer.h"
#include "RHIShader.h"
#include "RHITexture.h"

namespace yamaneko_engine::director {
	class RHICommandList {
	public:
		virtual void Clear(float r, float g, float b, float a) = 0;
		virtual void SetViewPort(int x, int y, int width, int height) = 0;
		virtual void SetDepthTest(bool enable) = 0;
		virtual void SetVertexBuffer(RHIBuffer* buffer) = 0;
		virtual void SetIndexBuffer(RHIBuffer* buffer) = 0;
		virtual void SetTexture(int slot, RHITexture* texture) = 0;
		virtual void SetShader(RHIShader* shader) = 0;
		virtual void Draw(uint32_t vertex_count, uint32_t start_vertex = 0) = 0;
		virtual void DrawIndexed(uint32_t index_count) = 0;
	};
}
