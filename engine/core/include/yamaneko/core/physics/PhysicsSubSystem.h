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

/// @file PhysicsSubSystem.h
/// 物理システムの初期化とシャットダウン、ランタイム中に機能を提供するクラスの定義。

#pragma once
#include <cstdint>
#include <memory>
#include <unordered_map>
#include "yamaneko/core/config/Config.h"
#include "yamaneko/core/physics/PhysicsTypes.h"

namespace yamaneko_engine {

    class PhysicsWorld3D;
    class PhysicsWorld2D;

    class PhysicsSubsystem {
    public:
        PhysicsSubsystem(const PhysicsSubsystem&) = delete;
        PhysicsSubsystem& operator=(const PhysicsSubsystem&) = delete;

        static PhysicsSubsystem& GetInstance();

		/// @brief 物理システムを初期化する 
        /// @note Config::Get().physics の設定で初期化する
        bool Initialize();
        bool Initialize(const Config::PhysicsConfig& config);
        void Shutdown();
        bool IsInitialized() const;

        /* 3D ワールド管理 */
        PhysicsWorldHandle CreateWorld3D();
        bool DestroyWorld3D(PhysicsWorldHandle handle);
        PhysicsWorld3D* GetWorld3D(PhysicsWorldHandle handle);

        /* 2D ワールド管理 */
        PhysicsWorldHandle CreateWorld2D();
        bool DestroyWorld2D(PhysicsWorldHandle handle);
        PhysicsWorld2D* GetWorld2D(PhysicsWorldHandle handle);

    private:
        PhysicsSubsystem() = default;
        ~PhysicsSubsystem();

        bool initialized_ = false;
        uint64_t next_world_id_ = 1;
        std::unordered_map<uint64_t, std::unique_ptr<PhysicsWorld3D>> worlds_3d_;
        std::unordered_map<uint64_t, std::unique_ptr<PhysicsWorld2D>> worlds_2d_;
    };

}
