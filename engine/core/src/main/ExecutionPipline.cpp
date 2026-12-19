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

/// @file ExecutionPipline.cpp
/// アプリケーションの実行パイプラインを操作するためのクラスの実装。

#include "yamaneko/core/main/ExecutionPipline.h"
#include "yamaneko/core/time/Time.h"
#include "yamaneko/core/main/Application.h"
#include <unordered_map>
#include <vector>
#include <algorithm>

namespace yamaneko_engine {
	/// @brief 実行パイプラインで使用する内部データを保持する構造体
	/// @note pImplで秘匿しています。
	struct ExecutionPipline::Impl {
        struct TaskEntry {
            std::string name;
            int priority = 0;
            PipelineCallback callback;
        };

        std::unordered_map<ExecutionPhase, std::vector<TaskEntry>> tasks;
		std::vector<PhaseChangedCallback> phase_changed_callbacks;
		bool is_running = true;     // このパイプラインはインスタンス時から実行中とみなされます。
        float fixed_time_step = 1.0f / 60.0f;
	};

	// ExecutionPipline のコンストラクタとデストラクタの実装
	ExecutionPipline::ExecutionPipline() : impl_(std::make_unique<Impl>()) {}
	ExecutionPipline::~ExecutionPipline() = default;

	// タスクを登録するメソッドの実装
    void ExecutionPipline::RegisterTask(ExecutionPhase phase, std::string name, int priority, PipelineCallback callback) {
		// 指定されたフェーズにタスクを追加し、優先度でソートします。
        impl_->tasks[phase].push_back({ name, priority, callback });
        std::stable_sort(impl_->tasks[phase].begin(), impl_->tasks[phase].end(), [](const Impl::TaskEntry& a, const Impl::TaskEntry& b) {
            return a.priority < b.priority;
        });
	}

	// 指定されたフェーズを実行するメソッドの実装
    void ExecutionPipline::ExecutePhase(ExecutionPhase phase, float delta_time) {
        for(auto& callback : impl_->phase_changed_callbacks) {
            callback(phase);
		}

		// 指定されたフェーズに登録されたタスクを順番に実行します。
        auto it = impl_->tasks.find(phase);
        if (it != impl_->tasks.end()) {
            for (const auto& task : it->second) {
                task.callback(delta_time);
            }
        }
	}

	// フレーム単位で実行するメソッドの実装
    void ExecutionPipline::Step(float delta_time) {
		// フェーズの全リストを取得し、順番に実行します。
		auto phases = GetExecutionPhasesInFrame();
        for (const auto& phase : phases) {
            if(phase == ExecutionPhase::FixedUpdate) {
                if(Application::Get()->GetTime().ShouldStepFixedUpdate()) {
                    ExecutePhase(phase, impl_->fixed_time_step);
				}
                continue;
			}

            ExecutePhase(phase, delta_time);
        }
    }

	// パイプラインの実行を停止する要求を出すメソッドの実装
    void ExecutionPipline::RequestShutdown() {
        impl_->is_running = false;
	}

    // パイプラインが実行中かどうかを返すメソッドの実装
    bool ExecutionPipline::IsRunning() const {
        return impl_->is_running;
	}

    void ExecutionPipline::RegisterPhaseChangedCallback(PhaseChangedCallback callback) {
		impl_->phase_changed_callbacks.push_back(callback);
    }
}
