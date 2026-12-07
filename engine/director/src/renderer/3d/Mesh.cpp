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

/// @file Mesh.cpp
/// メッシュに関するクラスの実装。

#include "yamaneko/director/renderer/3d/Mesh.h"
#include "yamaneko/core/debug/Log.h"
#include "yamaneko/director/rhi/RHI.h"
#include <array>

namespace yamaneko_engine::director {
	Mesh::Mesh(
		std::vector<Vertex> vertices, 
		std::vector<unsigned int> indices, 
		std::vector<RHITexture*> textures
	) :
		vertices_(std::move(vertices)),
		indices_(std::move(indices)),
		textures_(std::move(textures))
	{
		SetUpMesh();
	}

	void Mesh::Draw(RHIShader& shader) {
		RHIDevice* device = RHI::GetDevice();
		if (device == nullptr) {
			Log::Write(Log::LogLevel::Error, "Mesh", "RHIDevice is not initialized.");
			return;
		}

		device->GetCommandList()->SetShader(&shader);

		unsigned int diffuse_nr = 1;
		unsigned int specular_nr = 1;
		bool diffuse_bound = false;

		for (unsigned int i = 0; i < textures_.size(); i++) {
			RHITexture* texture = textures_[i];
			if (!texture) continue;

			TextureType type = texture->GetType();
			std::string number = (type == TextureType::Diffuse) ? std::to_string(diffuse_nr++) : std::to_string(specular_nr++);

			if (type == TextureType::Diffuse && number == "1") {
				diffuse_bound = true;
			}

			shader.SetSampler2D((TextureTypeToString(type) + number).c_str(), i);
			device->GetCommandList()->SetTexture(i, texture);
		}

		// diffuse未設定時は白テクスチャを使う
		if (!diffuse_bound) {
			static RHITexture* white_texture = nullptr;
			if (white_texture == nullptr) {
				static const std::array<unsigned char, 4> white_pixel = { 255, 255, 255, 255 };
				white_texture = device->CreateTexture2D(1, 1, TextureType::Diffuse, white_pixel.data());
			}
			shader.SetSampler2D("texture_diffuse1", 0);
			device->GetCommandList()->SetTexture(0, white_texture);
		}

		device->GetCommandList()->SetVertexBuffer(vertex_buffer_.get());
		device->GetCommandList()->SetIndexBuffer(elements_buffer_.get());
		device->GetCommandList()->DrawIndexed(indices_.size());
	}

	void Mesh::SetUpMesh() {
		RHIDevice* device = RHI::GetDevice();
		if (device == nullptr) {
			Log::Write(Log::LogLevel::Error, "Mesh", "RHIDevice is not initialized.");
			return;
		}

		vertex_buffer_.reset(device->CreateVertexBuffer(vertices_.size() * sizeof(Vertex), vertices_.data()));
		elements_buffer_.reset(device->CreateIndexBuffer(indices_.size() * sizeof(unsigned int), indices_.data()));
	}
}
