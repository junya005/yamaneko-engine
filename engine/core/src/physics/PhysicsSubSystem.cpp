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

/// @file PhysicsSubSystem.cpp
/// 物理システムの初期化とシャットダウン、ランタイム中に機能を提供するクラスの実装。

#include "yamaneko/core/physics/PhysicsSubsystem.h"
#include "yamaneko/core/physics/PhysicsWorld3D.h"
#include "yamaneko/core/physics/PhysicsWorld2D.h"
#include "physics/backend/JoltBackend.h"
#include "yamaneko/core/debug/Log.h"

namespace yamaneko_engine {
    PhysicsSubsystem::~PhysicsSubsystem() {
        // 呼び出し側が Shutdown() を忘れてもプロセス終了時に安全に解放する
        Shutdown();
    }

    PhysicsSubsystem& PhysicsSubsystem::GetInstance() {
        // スレッドセーフにするために、Meyers' Singletonを採用
        static PhysicsSubsystem instance;
        return instance;
    }

    bool PhysicsSubsystem::Initialize() {
        return Initialize(Config::Get().physics);
    }

    bool PhysicsSubsystem::Initialize(const Config::PhysicsConfig& config) {
        if (initialized_) {
            return true;
        }

        if (!jolt_backend::Initialize(config)) {
            LOG_ERROR("Physics", "Failed to initialize Jolt backend.");
            return false;
        }

        config_ = config;
        initialized_ = true;
        LOG_INFO("Physics", "PhysicsSubsystem initialized.");
        return true;
    }

    void PhysicsSubsystem::Shutdown() {
        if (!initialized_) {
            return;
        }

        worlds_3d_.clear();
        worlds_2d_.clear();

        jolt_backend::Shutdown();

        initialized_ = false;
        LOG_INFO("Physics", "PhysicsSubsystem shut down.");
    }

    bool PhysicsSubsystem::IsInitialized() const {
        return initialized_;
    }

    /* 3D ワールド管理 */

    PhysicsWorldHandle PhysicsSubsystem::CreateWorld3D() {
        if (!initialized_) {
            LOG_ERROR("Physics", "Cannot create PhysicsWorld3D before PhysicsSubsystem::Initialize().");
            return {};
        }

        const uint64_t id = next_world_id_++;
        worlds_3d_.emplace(id, std::make_unique<PhysicsWorld3D>(config_));
        return PhysicsWorldHandle{ id };
    }

    bool PhysicsSubsystem::DestroyWorld3D(PhysicsWorldHandle handle) {
        if (!handle.IsValid()) {
            return false;
        }
        return worlds_3d_.erase(handle.value) > 0;
    }

    PhysicsWorld3D* PhysicsSubsystem::GetWorld3D(PhysicsWorldHandle handle) {
        if (!handle.IsValid()) {
            return nullptr;
        }
        auto it = worlds_3d_.find(handle.value);
        return it != worlds_3d_.end() ? it->second.get() : nullptr;
    }

    /* 2D ワールド管理 */

    PhysicsWorldHandle PhysicsSubsystem::CreateWorld2D() {
        if (!initialized_) {
            LOG_ERROR("Physics", "Cannot create PhysicsWorld2D before PhysicsSubsystem::Initialize().");
            return {};
        }

        const uint64_t id = next_world_id_++;
        worlds_2d_.emplace(id, std::make_unique<PhysicsWorld2D>(config_));
        return PhysicsWorldHandle{ id };
    }

    bool PhysicsSubsystem::DestroyWorld2D(PhysicsWorldHandle handle) {
        if (!handle.IsValid()) {
            return false;
        }
        return worlds_2d_.erase(handle.value) > 0;
    }

    PhysicsWorld2D* PhysicsSubsystem::GetWorld2D(PhysicsWorldHandle handle) {
        if (!handle.IsValid()) {
            return nullptr;
        }
        auto it = worlds_2d_.find(handle.value);
        return it != worlds_2d_.end() ? it->second.get() : nullptr;
    }
}
