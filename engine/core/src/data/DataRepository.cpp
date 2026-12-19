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

/// @file DataRepository.cpp
/// データセットを管理するクラスの定義。

#include "yamaneko/core/data/DataRepository.h"

namespace yamaneko_engine {

	// Entity 管理

	UUID DataRepository::CreateEntity(const std::string& name, const std::string& tag) {
		if(access_mode_ == DataAccessMode::ReadOnly) {
			LOG_WARNING("DataRepository", "Cannot create entity in ReadOnly mode.");
			return UUID::GetNil();
		}

		return entity_registry_.Create(name, tag).id;
	}

	bool DataRepository::DestroyEntity(const UUID& entity_id) {
		if (access_mode_ == DataAccessMode::ReadOnly) {
			LOG_WARNING("DataRepository", "Cannot destroy entity in ReadOnly mode.");
			return false;
		}

		if (!entity_registry_.IsExist(entity_id)) {
			LOG_WARNING("DataRepository", std::string("Entity with ID")+ entity_id.ToString() + " does not exist.");
			return false;
		}

		std::vector<UUID> destroyed_entities = entity_registry_.Destroy(entity_id);
		for (const auto& destroyed_entity_id : destroyed_entities) {
			NotifyEntityDestroyed(destroyed_entity_id);
		}
		return true;
	}

	// イベント通知の実装

	void DataRepository::NotifyEntityDestroyed(const UUID& entity_id) {
		for (auto& [type_index, data_set] : data_sets_) {
			data_set->OnEntityDestroyed(entity_id);
		}
	}

	void DataRepository::ClearAll() {
		for (auto& [type_index, data_set] : data_sets_) {
			data_set->Clear();
		}
	}

	void DataRepository::SetAccessMode(DataAccessMode mode) {
		access_mode_ = mode;
	}

	DataAccessMode DataRepository::GetAccessMode() const {
		return access_mode_;
	}

	void DataRepository::OnPhaseChanged(ExecutionPhase phase) {
		bool is_read_only_phase = (phase == ExecutionPhase::Render || phase == ExecutionPhase::Present);
		
		if(is_read_only_phase) {
			SetAccessMode(DataAccessMode::ReadOnly);
		} else {
			SetAccessMode(DataAccessMode::ReadWrite);
		}
	}

}
