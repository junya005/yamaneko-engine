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
	// 登録・管理APIの実装

	template<std::derived_from<DataSet> T, typename... Args>
	T& DataRepository::Register(Args&&... args){
		std::type_index type_index(typeid(T));
		if (data_sets_.find(type_index) != data_sets_.end()) {
			LOG_WARNING("DataRepository", "DataSet of type {} is already registered.", type_index.name());
			return *static_cast<T*>(data_sets_[type_index]);
		}
		T* new_data_set = new T(std::forward<Args>(args)...);
		data_sets_[type_index] = new_data_set;
		return *new_data_set;
	}

	template<std::derived_from<DataSet> T, typename... Args>
	void DataRepository::Unregister(Args&&... args){
		std::type_index type_index(typeid(T));
		auto it = data_sets_.find(type_index);
		if (it != data_sets_.end()) {
			delete it->second;
			data_sets_.erase(it);
		} else {
			LOG_WARNING("DataRepository", "DataSet of type {} is not registered.", type_index.name());
		}
	}

	template<std::derived_from<DataSet> T, typename... Args>
	bool DataRepository::Has(Args&&... args) const {
		std::type_index type_index(typeid(T));
		return data_sets_.find(type_index) != data_sets_.end();
	}

	// Query APIの実装

	template<std::derived_from<DataSet> T>
	const T* DataRepository::TryGet() const {
		std::type_index type_index(typeid(T));
		auto it = data_sets_.find(type_index);
		if (it != data_sets_.end()) {
			return static_cast<const T*>(it->second);
		}
		return nullptr;
	}
	
	template<std::derived_from<DataSet> T>
	const T& DataRepository::Get() const {
		const T* data_set = TryGet<T>();
		if (!data_set) {
			LOG_ERROR("DataRepository", "DataSet of type {} is not registered.", typeid(T).name());
			throw std::runtime_error("DataSet not registered");
		}
		return *data_set;
	}

	// Command APIの実装

	template<std::derived_from<DataSet> T, typename Func>
	bool DataRepository::Write(Func&& command_func) {
		if(access_mode_ == DataAccessMode::ReadOnly) {
			LOG_ERROR("DataRepository", "Cannot write to DataSet of type {} in ReadOnly mode.", typeid(T).name());
			return false;
		}

		T* data_set = const_cast<T*>(TryGet<T>());
		if (!data_set) {
			LOG_ERROR("DataRepository", "DataSet of type {} is not registered.", typeid(T).name());
			return false;
		}
		command_func(*data_set);
		return true;
	}

	// TODO: ここにコマンドキューの実装を追加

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
