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

/// @file Log.h
/// ログに関する列挙子と構造体、関数の宣言と定義。

#pragma once

#include <cstddef>
#include <deque>
#include <format>
#include <iostream>
#include <mutex>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

// ログ出力を簡易的に行えるマクロの定義
#define LOG_TRACE(category, message) yamaneko_engine::Log::Write( \
			yamaneko_engine::Log::LogLevel::Trace, \
			category, \
			message + std::string(" [") + __FILE__ + ":" + std::to_string(__LINE__) + "]")

#define LOG_DEBUG(category, message) yamaneko_engine::Log::Write( \
			yamaneko_engine::Log::LogLevel::Debug, \
			category, \
			message + std::string(" [") + __FILE__ + ":" + std::to_string(__LINE__) + "]")

#define LOG_INFO(category, message) yamaneko_engine::Log::Write( \
			yamaneko_engine::Log::LogLevel::Info, \
			category, \
			message + std::string(" [") + __FILE__ + ":" + std::to_string(__LINE__) + "]")

#define LOG_WARNING(category, message) yamaneko_engine::Log::Write( \
			yamaneko_engine::Log::LogLevel::Warning, \
			category, \
			message + std::string(" [") + __FILE__ + ":" + std::to_string(__LINE__) + "]")

#define LOG_ERROR(category, message) yamaneko_engine::Log::Write( \
			yamaneko_engine::Log::LogLevel::Error, \
			category, \
			message + std::string(" [") + __FILE__ + ":" + std::to_string(__LINE__) + "]")

namespace yamaneko_engine::Log {
	/// @brief ログのレベル
	enum class LogLevel {
		Trace,
		Debug,
		Info,
		Warning,
		Error,
		Critical
	};

	/// @brief ログのレベル名を取得します
	/// @param level ログのレベル
	/// @return 文字列
	inline const char* GetLogLevelName(LogLevel level) noexcept {
		switch (level) {
		case LogLevel::Trace:    return "TRACE";
		case LogLevel::Debug:    return "DEBUG";
		case LogLevel::Info:     return "INFO";
		case LogLevel::Warning:  return "WARN";
		case LogLevel::Error:    return "ERROR";
		case LogLevel::Critical: return "CRITICAL";
		}
		return "UNKNOWN";
	}

	/// @brief ログの出力に必要なデータの構造体
	struct LogEntry {
		LogLevel level;
		std::string category;
		std::string message;
	};

	namespace{
		[[nondiscard]]
		bool ShouldLog(LogLevel level);

		[[nondiscard]]
		bool IsHistoryEnabled();

		void OutputLog(std::string_view log_level_name, std::string_view category, std::string_view message);

		void AppendHistoryUnlocked(LogEntry&& entry);
	}

	void Initialize(std::size_t capacity = 2000);
	void Shutdown();
	
	void SetMinimumLevel(LogLevel level);	
	void Write(LogLevel level, std::string_view category, std::string_view message);
	template<class... Args>
	void Writef(LogLevel level, std::string_view category, std::format_string<Args...> format, Args&&... args);
	[[nodiscard]]
	std::vector<LogEntry> Snapshot();
	void Clear();
}
