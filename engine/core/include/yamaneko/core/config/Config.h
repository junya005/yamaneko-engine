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

/// @file Config.h
/// エンジンの設定に関する構造体、クラスの定義。

#pragma once

#include <string>

namespace yamaneko_engine::Config {
	struct WindowConfig {
		std::string title = "Template Game";
		int width = 1280;
		int height = 720;
		bool vsync = true;
		bool full_screen = false;
	};
	
	struct EngineConfigData {
		WindowConfig window;
	};
	
	EngineConfigData& Get();
	void Set(const EngineConfigData& data);
	bool Load(const std::string& path);
	bool Save(const std::string& path);
}
