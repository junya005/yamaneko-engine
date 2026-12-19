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

/// @file EntityDataSet.h
/// Entityを使ったデータを定義するためのクラステンプレートの宣言。

#pragma once
#include "yamaneko/core/UUID.h"
#include "yamaneko/core/data/DataSet.h"
#include <string>
#include <vector>
#include <unordered_map>

namespace yamaneko_engine{
	template<typename T>
	class EntityDataSet : public DataSet {
	public:
		void Set(const UUID& entity_id, const T& data) {
			entities_[entity_id] = data;
		}

		bool Remove(const UUID& entity_id) {
			return entities_.erase(entity_id) > 0;
		}

		T* FindMutable(const UUID& entity_id) {
			auto it = entities_.find(entity_id);
			if (it != entities_.end()) {
				return &it->second;
			}
			return nullptr;
		}

		const T* Find(const UUID& entity_id) const {
			auto it = entities_.find(entity_id);
			if (it != entities_.end()) {
				return &it->second;
			}
			return nullptr;
		}

		bool Contains(const UUID& entity_id) const {
			return entities_.find(entity_id) != entities_.end();
		}

		std::unordered_map<UUID, T>& GetAll() {
			return entities_;
		}

		void Clear() override {
			entities_.clear();
		}

		void OnEntityDestroyed(const UUID& entity_id) override {
			entities_.erase(entity_id);
		}

	private:
		std::unordered_map<UUID, T> entities_;
	};
}
