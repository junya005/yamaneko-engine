/// <file>Clock.h</file>
/// <summary>
/// デルタタイムや固定ステップを管理するクラスの宣言。
/// </summary>
/// <remarks>
/// Copyright (c) 2026 junya005
///
/// https://github.com/junya005/yamaneko-engine
/// </remarks>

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
