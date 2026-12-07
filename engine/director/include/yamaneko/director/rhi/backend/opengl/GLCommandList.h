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

/// @file GLCommandList.h
/// OpenGLコマンドリスト操作に関するクラスの定義。

#pragma once

#include "yamaneko/director/rhi/RHICommandList.h"
#include "GLBuffer.h"
#include "GLTexture.h"
#include "GLShader.h"
#include <glad/glad.h>

namespace yamaneko_engine::director {
	class GLCommandList : public RHICommandList {
	public:
		void Clear(float r, float g, float b, float a) override {
			glClearColor(r, g, b, a);
			glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
		}

		void SetViewPort(int x, int y, int width, int height) override {
			glViewport(x, y, width, height);
		}

		void SetDepthTest(bool enable) override {
			if (enable)
				glEnable(GL_DEPTH_TEST);
			else
				glDisable(GL_DEPTH_TEST);
		}

		void SetVertexBuffer(RHIBuffer* buffer) override {
			GLBuffer* gl_buffer = static_cast<GLBuffer*>(buffer);
			if (!gl_buffer) return;

			if (gl_buffer->GetVAO() != 0)
			{
				glBindVertexArray(gl_buffer->GetVAO());
			}
		}

		void SetIndexBuffer(RHIBuffer* buffer) override {
			GLBuffer* gl_buffer = static_cast<GLBuffer*>(buffer);
			if (!gl_buffer) return;

			glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, gl_buffer->GetID());
		}

		void SetTexture(int slot, RHITexture* texture) override {
			GLTexture* gl_texture = static_cast<GLTexture*>(texture);
			if (!gl_texture) return;

			glActiveTexture(GL_TEXTURE0 + slot);
			glBindTexture(GL_TEXTURE_2D, gl_texture->GetID());
		}

		void SetShader(RHIShader* shader) override {
			GLShader* gl_shader = static_cast<GLShader*>(shader);
			if (!gl_shader) return;

			glUseProgram(gl_shader->GetID());
		}

		void Draw(uint32_t vertex_count, uint32_t start_vertex = 0) override {
			glDrawArrays(GL_TRIANGLES, start_vertex, vertex_count);
		}

		void DrawIndexed(uint32_t index_count) override {
			glDrawElements(GL_TRIANGLES, index_count, GL_UNSIGNED_INT, 0);
		}
	};
}
