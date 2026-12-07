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

/// @file MediaLoader.cpp
/// メディアの読み込みに関するクラスの実装。

#pragma once

#include "yamaneko/director/platform/sdl/MediaLoader.h"
#include <SDL_image.h>

namespace yamaneko_engine::director {
	SDL_Surface* MediaLoader::GetSurface(const std::string& path) {
		SDL_Surface* surface = IMG_Load(path.c_str());
		if (!surface) {
			return nullptr;
		}
		return surface;
	}

	SDL_Surface* MediaLoader::ConvertSurfaceFormat(SDL_Surface* surface, Uint32 pixel_format) {
		if (!surface) {
			return nullptr;
		}
		SDL_Surface* converted_surface = SDL_ConvertSurfaceFormat(surface, pixel_format, 0);
		if (!converted_surface) {
			return nullptr;
		}
		return converted_surface;
	}
}
