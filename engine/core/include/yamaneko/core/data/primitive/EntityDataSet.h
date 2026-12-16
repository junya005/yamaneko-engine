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
/// entityのデータを管理するクラスの宣言。

#pragma once
#include "yamaneko/core/UUID.h"
#include <string>
#include <vector>
#include <unordered_map>

namespace yamaneko_engine{
	struct EntityRecord{
		UUID id;
		std::string name;
		std::string tag;
		bool is_active;
		UUID parent_id = UUID::GetNil();
		std::vector<UUID> children_ids;
	};
	
	class EntityDataSet : public DataSet {
	public:
		EntityDataSet() = default;
		~EntityDataSet() override;
		void Clear() override;
		void OnEntityDestroyed(const UUID& entity_id) override;
	private:
		std::unordered_map<UUID, EntityRecord> entities_;
	};
}
