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
		bool ShouldStepFixedUpdate() const;
		void Reset();

		float GetDeltaTime() const;
		float GetUnscaledDeltaTime() const;
		float GetFixedDeltaTime() const;
		double GetTotalTime() const;

		void SetTimeScale(double scale);
		double GetTimeScale() const;

	private:
		struct Impl;
		std::unique_ptr<Impl> impl_;
	};
}
