/// <file>Config.h</file>
/// <summary>
/// エンジンの設定に関する構造体、クラスの定義。
/// </summary>
/// <remarks>
/// Copyright (c) 2026 junya005
/// 
/// This software is released under the MIT License.
/// https://github.com/junya005/yamaneko-engine
/// </remarks>

#pragma once
#include <string>
#include "yamaneko/core/math/Math.h"

namespace yamaneko_engine::Config {
	struct WindowConfig {
		std::string title = "Template Game";
		int width = 1280;
		int height = 720;
		bool vsync = true;
		bool full_screen = false;
	};

	struct PhysicsConfig {
		Vector3 gravity = Vector3(0.0f, -9.81f, 0.0f);
		unsigned int max_worker_threads = 0;
		unsigned int temp_allocator_size_mb = 10;
		unsigned int max_bodies = 65536;
		unsigned int max_body_pairs = 65536;
		unsigned int max_contact_constraints = 10240;
	};
	
	struct EngineConfigData {
		WindowConfig window;
		PhysicsConfig physics;
	};
	
	EngineConfigData& Get();
	void Set(const EngineConfigData& data);
	bool Load(const std::string& path);
	bool Save(const std::string& path);
}
