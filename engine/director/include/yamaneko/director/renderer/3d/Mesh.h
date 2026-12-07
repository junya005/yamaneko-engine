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

/// @file Mesh.h
/// メッシュに関するクラスの定義。

#pragma once

#include <vector>
#include <string>
#include <memory>
#include "yamaneko/director/rhi/RHITexture.h"
#include "yamaneko/director/rhi/RHIShader.h"
#include "yamaneko/director/rhi/RHIBuffer.h"
#include "yamaneko/director/rhi/RHIDevice.h"
#include "Vertex.h"

namespace yamaneko_engine::director {
	class Mesh {
	public:
		const std::vector<Vertex>& GetVertices() const { return vertices_; }
		const std::vector<unsigned int>& GetIndices() const { return indices_; }
		const std::vector<RHITexture*>& GetTextures() const { return textures_; }

		Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices, std::vector<RHITexture*> textures);
		void Draw(RHIShader& shader);
	private:
		std::vector<Vertex> vertices_;
		std::vector<unsigned int> indices_;
		std::vector<RHITexture*> textures_;

		std::unique_ptr<RHIBuffer> vertex_buffer_;
		std::unique_ptr<RHIBuffer> elements_buffer_;
		void SetUpMesh();
	};
}
