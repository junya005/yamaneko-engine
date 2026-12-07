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

/// @file Model.h
/// モデルに関するクラスの定義。

#pragma once

#include <string>
#include <vector>
#include <glm/glm.hpp>
#include <assimp/scene.h>
#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include "Mesh.h"
#include "yamaneko/director/rhi/RHIDevice.h"
#include "yamaneko/director/rhi/RHIShader.h"
#include "yamaneko/director/rhi/RHITexture.h"

namespace yamaneko_engine::director {
	class Model {
	public:
		Model(const char* path) {
			LoadModel(path);
		}
		void Draw(RHIShader& shader);
	private:
		std::vector<Mesh> meshes;
		std::string directory;

		void LoadModel(std::string path);
		void ProcessNode(aiNode* node, const aiScene* scene);
		Mesh ProcessMesh(aiMesh* mesh, const aiScene* scene);
		std::vector<RHITexture*> LoadMaterialTextures(aiMaterial* mat, aiTextureType type, std::string type_name);
	};
}
