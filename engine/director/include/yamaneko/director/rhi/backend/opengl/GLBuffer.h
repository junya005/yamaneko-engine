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

/// @file GLBuffer.h
/// OpenGLバッファ操作に関するクラスの定義。

#pragma once

#include "yamaneko/director/rhi/RHIBuffer.h"
#include <glad/glad.h>

namespace yamaneko_engine::director {
	class GLBuffer : public RHIBuffer {
    public:
		GLBuffer(unsigned int target, size_t size, const void* data, unsigned int usage = GL_STATIC_DRAW)
            : target_(target), size_(size), id_(0)
        {
            // VAOはOpenGLのみなので、ここで生成
            if (target == GL_ARRAY_BUFFER) {
                glGenVertexArrays(1, &vao_);
                glBindVertexArray(vao_);
            }

            glGenBuffers(1, &id_);
            glBindBuffer(target_, id_);
            glBufferData(target_, size, data, usage);

            if (target_ == GL_ARRAY_BUFFER) {
                struct VertexLayout {
                    float pos[3];
                    float normal[3];
                    float uv[2];
                };

                GLsizei stride = sizeof(VertexLayout);

                glEnableVertexAttribArray(0);
                glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);

                glEnableVertexAttribArray(1);
                glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, (void*)(sizeof(float) * 3));

                glEnableVertexAttribArray(2);
                glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, (void*)(sizeof(float) * 6));

                glBindVertexArray(0);
            }

            glBindBuffer(target_, 0);
        }

        ~GLBuffer() {
            if (id_ != 0) {
                glDeleteBuffers(1, &id_);
                id_ = 0;
            }

            if (vao_ != 0) {
                glDeleteVertexArrays(1, &vao_);
                vao_ = 0;
            }
        }

        GLBuffer(const GLBuffer&) = delete;
        GLBuffer& operator=(const GLBuffer&) = delete;

        void UpdateData(const void* data, size_t size, size_t offset = 0) override {
            glBindBuffer(target_, id_);
            glBufferSubData(target_, offset, size, data);
            glBindBuffer(target_, 0);
        }

        size_t GetSize() override { return size_; }

        unsigned int GetID() const { return id_; }
        unsigned int GetVAO() const { return vao_; }
        unsigned int GetTarget() const { return target_; }

    private:
        unsigned int id_ = 0;
        unsigned int vao_ = 0;
        unsigned int target_ = GL_ARRAY_BUFFER;
        size_t size_ = 0;
    };
}
