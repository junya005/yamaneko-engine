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

/// @file Time.h
/// デルタタイムや固定ステップを管理するクラスの宣言。

#pragma once
#include <chrono>
#include <memory>

namespace yamaneko_engine {
	class Time {
	public:
		using Clock = std::chrono::steady_clock;
		using TimePoint = std::chrono::time_point<Clock>;

		Time(double fixed_delta_time = 1.0 / 60.0, double max_delta_time = 0.25);
		~Time();

		// コピーコンストラクタとコピー代入演算子を禁止
		Time(const Time&) = delete;
		Time& operator = (const Time&) = delete;

		void Update();
		bool ShouldStepFixedUpdate();
		void Reset();

		float GetDeltaTime() const;
		float GetUnscaledDeltaTime() const;
		float GetFixedDeltaTime() const;
		double GetTotalTime() const;

		void SetTimeScale(double scale);
		double GetTimeScale() const;

	private:
		const double fixed_delta_time_; // 固定更新間隔（秒）例: 0.01666...
        const double max_delta_time_;   // 最大許容デルタタイム（秒）

        TimePoint last_time_;
        double unscaled_delta_time_ = 0.0;
        double delta_time_ = 0.0;
        double accumulator_ = 0.0;
        double total_time_ = 0.0;
        double time_scale_ = 1.0;

	};
}
