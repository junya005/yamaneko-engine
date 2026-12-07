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

/// @file RHIDevice.h
/// デバイス操作に関するクラスの定義。

#pragma once

#include "RHIBuffer.h"
#include "RHIShader.h"
#include "RHICommandList.h"
#include <string>

namespace yamaneko_engine::director {
    class RHIDevice {
    public:
        virtual ~RHIDevice() = default;
        virtual bool Initialize(void* windowHandle) = 0;
        virtual void Present() = 0;
        virtual RHIBuffer* CreateVertexBuffer(size_t size, const void* data) = 0;
        virtual RHIBuffer* CreateIndexBuffer(size_t size, const void* data) = 0;
		virtual RHITexture* CreateTexture2D(int width, int height, TextureType type, const void* data) = 0;
        virtual RHIShader* CreateShader(const std::string& vertexSrc, const std::string& fragmentSrc) = 0;
        virtual RHICommandList* GetCommandList() = 0;
    };
}
