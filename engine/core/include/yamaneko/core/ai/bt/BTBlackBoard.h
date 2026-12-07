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

/// @file BTBlackBoard.h
/// BTBlackBoardの宣言。

#pragma once
#include <any>
#include <unordered_map>
#include <string>
#include "yamaneko/core/debug/Log.h"

namespace yamaneko_engine::ai {
	struct BTBlackBoardKey {
	public:
		std::string key;
		std::any value;

		BTBlackBoardKey() = default;
		BTBlackBoardKey(const std::string& k, const std::any& v) : key(k), value(v) {}
	};

	class BTBlackBoard {
	public:
		BTBlackBoard() = default;
		~BTBlackBoard() = default;

		template<typename T>
		void SetValue(const std::string& key, const T& value) {
			data_[key] = BTBlackBoardKey(key, value);
		}

		template<typename T>
		[[nodiscard]]T GetValue(const std::string& key) const {
			auto it = data_.find(key);
			if (it != data_.end()) {
				return std::any_cast<T>(it->second.value);
			}
			LOG_ERROR("BehaviorTree", "Key not found in blackboard: " + key);
			return T{};
		}

		template<typename T>
		[[nodiscard]]bool ConstainsValue(const std::string& key) const {
			auto it = data_.find(key);
			if (it != data_.end()) {
				return std::any_cast<T>(&it->second.value) != nullptr;
			}
			return false;
		}

		void EraseValue(const std::string& key) {
			data_.erase(key);
		}
	private:
		std::unordered_map<std::string, BTBlackBoardKey> data_;
	};
}