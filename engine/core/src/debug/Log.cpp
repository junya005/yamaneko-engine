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

/// @file Log.cpp
/// ログに関する関数の実装。

#include "yamaneko/core/debug/Log.h"

namespace yamaneko_engine::Log {
	namespace {
		std::mutex mutex_;
		std::deque<LogEntry> entries_;
		std::size_t capacity_;
		LogLevel minimum_level_;

		[[nondiscard]]
		bool ShouldLog(LogLevel level) {
			return level >= minimum_level_;
		}

		[[nondiscard]]
		bool IsHistoryEnabled() {
			return capacity_ > 0;
		}

		void OutputLog(
			std::string_view log_level_name,
			std::string_view category,
			std::string_view message
		) {
			std::clog
				<< '[' << log_level_name << "] "
				<< '[' << category << "] "
				<< message << '\n';
		}

		void AppendHistoryUnlocked(LogEntry&& entry) {
			if (entries_.size() >= capacity_) {
				entries_.pop_front();
			}

			entries_.push_back(std::move(entry));
		}
	}
	
	/// @brief ログの最低レベルを設定します
	/// @param level 
	void SetMinimumLevel(LogLevel level) {
		std::scoped_lock lock(mutex_);
		minimum_level_ = level;
	}

	/// @brief ログシステムを初期化します
	/// @param capacity 保存するログの許容量
	void Initialize(std::size_t capacity) {
		capacity_ = capacity;
		SetMinimumLevel(LogLevel::Trace);
	}

	/// @brief ログシステムをシャットダウンします
	void Shutdown() {
		std::scoped_lock lock(mutex_);
		entries_.clear();
		capacity_ = 0;
	}
	
	/// @brief ログを書きます
	/// @param level ログのレベル
	/// @param category ログのカテゴリ
	/// @param message ログのメッセージ
	void Write(
		LogLevel level,
		std::string_view category,
		std::string_view message
	) {
		std::scoped_lock lock(mutex_);

		if (!ShouldLog(level)) {
			return;
		}

		OutputLog(GetLogLevelName(level), category, message);

		if (!IsHistoryEnabled()) {
			return;
		}

		LogEntry entry{
			level,
			std::string(category),
			std::string(message)
		};

		AppendHistoryUnlocked(std::move(entry));
	}

	/// @brief 数値の中身をログとして出力します
	/// @tparam ...Args 出力したい数値の型配列
	/// @param level ログのレベル
	/// @param category ログのカテゴリ
	/// @param format ログのメッセージのフォーマット
	/// @param ...args フォーマットに埋め込む数値の配列
	template<class... Args>
	void Writef(
		LogLevel level,
		std::string_view category,
		std::format_string<Args...> format,
		Args&&... args
	) {
		Write(
			level,
			category,
			std::format(format, std::forward<Args>(args)...)
		);
	}

	/// @brief ログ履歴をコピーして返します。
	/// @return ログ履歴の配列
	[[nodiscard]]
	std::vector<LogEntry> Snapshot() {
		std::scoped_lock lock(mutex_);
		return std::vector<LogEntry>(
			entries_.begin(), entries_.end()
		);
	}

	/// @brief ログ履歴を削除します
	void Clear() {
		std::scoped_lock lock(mutex_);
		entries_.clear();
	}
}