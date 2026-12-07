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

/// @file MediaLoader.h
/// メディアの読み込みに関するクラスの宣言。

#pragma once

#include "SDL2/SDL.h"
#include <string>

namespace yamaneko_engine::director {
	class MediaLoader {
	public:
		static SDL_Surface* GetSurface(const std::string& path);
		static SDL_Surface* ConvertSurfaceFormat(SDL_Surface* surface, Uint32 pixel_format);
	};
}
