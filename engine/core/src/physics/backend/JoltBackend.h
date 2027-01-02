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

/// @file JoltBackend.h
/// Jolt Physicsのボイラープレート及びユーティリティを提供する名前空間の宣言。

#pragma once
#include "yamaneko/core/config/Config.h"

namespace JPH {
	class TempAllocator;
	class JobSystem;
}

namespace yamaneko_engine::jolt_backend {
	bool Initialize(const Config::PhysicsConfig& config);
	void Shutdown();
	bool IsInitialized();

	JPH::TempAllocator* GetTempAllocator();
	JPH::JobSystem* GetJobSystem();
}

