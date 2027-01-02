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

/// @file JoltBackend.cpp
/// Jolt Physicsのボイラープレート及びユーティリティを提供する名前空間の実装。

#include <Jolt/Jolt.h>
#include <Jolt/RegisterTypes.h>
#include <Jolt/Core/Factory.h>
#include <Jolt/Core/TempAllocator.h>
#include <Jolt/Core/JobSystemThreadPool.h>

#include "physics/backend/JoltBackend.h"
#include "yamaneko/core/debug/Log.h"

#include <algorithm>
#include <cstdarg>
#include <cstdio>
#include <memory>
#include <thread>

namespace yamaneko_engine::jolt_backend {
	namespace {
		bool is_initialized = false;
		std::unique_ptr<JPH::TempAllocator> temp_allocator;
		std::unique_ptr<JPH::JobSystem> job_system;

		void TraceImpl(const char* inFMT, ...) {
			va_list args;
			va_start(args, inFMT);
			char buffer[1024];
			vsnprintf(buffer, sizeof(buffer), inFMT, args);
			va_end(args);
			LOG_TRACE("Jolt", std::string(buffer));
		}

#ifdef JPH_ENABLE_ASSERTS
		bool AssertFailedImpl(const char* inExpression, const char* inMessage, const char* inFile, JPH::uint inLine) {
			std::string message = std::string(inFile) + ":" + 
								std::string(inLine) + 
								"(" + inExpression + ")" + 
								(inMessage != nullptr ? inMessage : ""));
			LOG_ERROR("Jolt", message);
			return true;
		}
#endif
	}

	bool Initialize(const Config::PhysicsConfig& config) {
		if (is_initialized) {
			return true;
		}

		JPH::RegisterDefaultAllocator();

		JPH::Trace = TraceImpl;
		JPH_IF_ENABLE_ASSERTS(JPH::AssertFailed = AssertFailedImpl);

		JPH::Factory::sInstance = new JPH::Factory();
		JPH::RegisterTypes();

		const uint32_t alloc_mb = std::max(1u, config.temp_allocator_size_mb);
		temp_allocator = std::make_unique<JPH::TempAllocatorImpl>(alloc_mb * 1024 * 1024);

		uint32_t worker_threads = config.max_worker_threads;
		if (worker_threads == 0) {
			const uint32_t hw = std::thread::hardware_concurrency();
			worker_threads = hw > 1 ? (hw - 1) : 1;
		}

		job_system = std::make_unique<JPH::JobSystemThreadPool>(
			JPH::cMaxPhysicsJobs,
			JPH::cMaxPhysicsBarriers, 
			worker_threads
		);

		is_initialized = true;
		return true;
	}

	void Shutdown() {
		if (!is_initialized) {
			return;
		}

		job_system.reset();
		temp_allocator.reset();

		JPH::UnregisterTypes();
		delete JPH::Factory::sInstance;
		JPH::Factory::sInstance = nullptr;

		is_initialized = false;
	}

	bool IsInitialized() {
		return is_initialized;
	}

	JPH::TempAllocator* GetTempAllocator() {
		return temp_allocator.get();
	}

	JPH::JobSystem* GetJobSystem() {
		return job_system.get();
	}
}
