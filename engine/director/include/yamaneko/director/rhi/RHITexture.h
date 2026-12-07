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

/// @file RHITexture.h
/// テクスチャ操作に関するクラスの定義。

#pragma once

#include <string>

namespace yamaneko_engine::director {
	enum TextureType {
		Diffuse,
		Specular,
	};

	inline std::string TextureTypeToString(TextureType type) {
		switch (type) {
		case TextureType::Diffuse:
			return "texture_diffuse";
		case TextureType::Specular:
			return "texture_specular";
		default:
			return "Unknown";
		}
	}

	class RHITexture {
	public:
		virtual ~RHITexture() = default;
		virtual int GetWidth() = 0;
		virtual int GetHeight() = 0;
		virtual TextureType GetType() = 0;
	};
}

