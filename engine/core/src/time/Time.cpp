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
	struct Time::Impl {
        Impl(
            double fixed_delta_time, 
            double max_delta_time, 
            TimePoint last_time
        ) : 
            fixed_delta_time_(fixed_delta_time), 
            max_delta_time_(max_delta_time), 
            last_time_(last_time) 
        {
		}

        const double fixed_delta_time_; // 固定更新間隔（秒）例: 0.01666...
        const double max_delta_time_;   // 最大許容デルタタイム（秒）

        TimePoint last_time_;
        double unscaled_delta_time_ = 0.0;
        double delta_time_ = 0.0;
        double accumulator_ = 0.0;
        double total_time_ = 0.0;
        double time_scale_ = 1.0;
	};

    Time::Time(
        double fixed_delta_time, 
        double max_delta_time
    ) : 
        impl_(std::make_unique<Impl>(fixed_delta_time, max_delta_time, Clock::now())
    ) 
    {

	}

	Time::~Time() = default;

    void Time::Update() {
        // 前フレームとの差を計算
        TimePoint current_time = Clock::now();
        std::chrono::duration<double> elapsed = current_time - impl_->last_time_;
        impl_->last_time_ = current_time;

		// unscaled_delta_time_を更新
		impl_->unscaled_delta_time_ = std::min(elapsed.count(), impl_->max_delta_time_);

		// delta_time_を更新
		impl_->delta_time_ = impl_->unscaled_delta_time_ * impl_->time_scale_;
        
        // 固定ステップ用にdelta_time_を蓄積
		impl_->accumulator_ += impl_->delta_time_;
		impl_->total_time_ += impl_->delta_time_;
	}

    bool Time::ShouldStepFixedUpdate() const {
		// 固定ステップの更新が必要かどうかを判定し、必要であればアキュムレータを消費
        if (impl_->accumulator_ >= impl_->fixed_delta_time_) {
			impl_->accumulator_ -= impl_->fixed_delta_time_;
            return true;
        }
        return false;
	}

    void Time::Reset() {
        impl_->last_time_ = Clock::now();
        impl_->unscaled_delta_time_ = 0.0;
        impl_->delta_time_ = 0.0;
        impl_->accumulator_ = 0.0;
        impl_->total_time_ = 0.0;
	}

    float Time::GetDeltaTime() const { return static_cast<float>(impl_->delta_time_); }
    float Time::GetUnscaledDeltaTime() const { return static_cast<float>(impl_->unscaled_delta_time_); }
    float Time::GetFixedDeltaTime() const { return static_cast<float>(impl_->fixed_delta_time_); }
    double Time::GetTotalTime() const { return impl_->total_time_; }

    void Time::SetTimeScale(double scale) { impl_->time_scale_ = std::max(0.0, scale); }
    double Time::GetTimeScale() const { return impl_->time_scale_; }
}
