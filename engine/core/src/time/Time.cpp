/// <file>Time.cpp</file>
/// <summary>
/// デルタタイムや固定ステップを管理するクラスの実装。
/// </summary>
/// <remarks>
/// Copyright (c) 2026 junya005
///
/// https://github.com/junya005/yamaneko-engine
/// </remarks>

#include "yamaneko/core/time/Time.h"
#include <algorithm>

namespace yamaneko_engine {
    Time::Time(
        double fixed_delta_time, 
        double max_delta_time
    ) : 
        fixed_delta_time_(fixed_delta_time), 
        max_delta_time_(max_delta_time), 
        last_time_(Clock::now())
    {

	}

	Time::~Time() = default;

    void Time::Update() {
        // 前フレームとの差を計算
        TimePoint current_time = Clock::now();
        std::chrono::duration<double> elapsed = current_time - last_time_;
        last_time_ = current_time;

		// unscaled_delta_time_を更新
		unscaled_delta_time_ = std::min(elapsed.count(), max_delta_time_);
		// delta_time_を更新
		delta_time_ = unscaled_delta_time_ * time_scale_;
        
        // 固定ステップ用にdelta_time_を蓄積
		accumulator_ += delta_time_;
		total_time_ += delta_time_;
	}

    bool Time::ShouldStepFixedUpdate() {
		// 固定ステップの更新が必要かどうかを判定し、必要であればアキュムレータを消費
        if (accumulator_ >= fixed_delta_time_) {
			accumulator_ -= fixed_delta_time_;
            return true;
        }
        return false;
	}

    void Time::Reset() {
        last_time_ = Clock::now();
        unscaled_delta_time_ = 0.0;
        delta_time_ = 0.0;
        accumulator_ = 0.0;
        total_time_ = 0.0;
	}

    float Time::GetDeltaTime() const { return static_cast<float>(delta_time_); }
    float Time::GetUnscaledDeltaTime() const { return static_cast<float>(unscaled_delta_time_); }
    float Time::GetFixedDeltaTime() const { return static_cast<float>(fixed_delta_time_); }
    double Time::GetTotalTime() const { return total_time_; }

    void Time::SetTimeScale(double scale) { time_scale_ = std::max(0.0, scale); }
    double Time::GetTimeScale() const { return time_scale_; }
}
