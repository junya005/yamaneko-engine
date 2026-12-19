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

/// @file TransformDomainService.cpp
/// トランスフォームドメインサービスクラスの定義。

#include "yamaneko/core/data/primitive/TransformDomainService.h"
#include "yamaneko/core/debug/Log.h"

namespace yamaneko_engine {
	void TransformDomainService::SetPosition(const UUID& entity_id, const Vector3& position) {
		auto& repository = GetRepository();

		if (repository.GetEntities().IsExist(entity_id) == false) {
			LOG_ERROR("TransformDomainService", std::string("Entity with ID ") + entity_id.ToString() + " does not exist.");
			return;
		}

		repository.Write<TransformDataSet>([&](TransformDataSet& transform_data_set) {
			auto* record = transform_data_set.FindMutable(entity_id);
			if (record) {
				record->local.position = position;
			}
		});
	}

	void TransformDomainService::SetRotation(const UUID& entity_id, const Quaternion& rotation) {
		auto& repository = GetRepository();

		if (repository.GetEntities().IsExist(entity_id) == false) {
			LOG_ERROR("TransformDomainService", std::string("Entity with ID ") + entity_id.ToString() + " does not exist.");
			return;
		}

		repository.Write<TransformDataSet>([&](TransformDataSet& transform_data_set) {
			auto* record = transform_data_set.FindMutable(entity_id);
			if (record) {
				record->local.rotation = rotation;
			}
		});
	}

	void TransformDomainService::SetScale(const UUID& entity_id, const Vector3& scale) {
		auto& repository = GetRepository();

		if (repository.GetEntities().IsExist(entity_id) == false) {
			LOG_ERROR("TransformDomainService", std::string("Entity with ID ") + entity_id.ToString() + " does not exist.");
			return;
		}

		repository.Write<TransformDataSet>([&](TransformDataSet& transform_data_set) {
			auto* record = transform_data_set.FindMutable(entity_id);
			if (record) {
				record->local.scale = scale;
			}
		});
	}

	void TransformDomainService::UpdateWorldMatrices() {
		auto& repository = GetRepository();
		const auto& entity_registry = repository.GetEntities();

		repository.Write<TransformDataSet>([&](TransformDataSet& transform_data_set) {
			// 子のWorldMatrixを階層順で更新するためのラムダ式を作成
			auto update_recursive = [&](auto& self, const UUID& entity_id, const Matrix4& parent_world_matrix) -> void {
				const EntityRecord* entity_record = GetRepository().GetEntities().Find(entity_id);
			
				// 子が存在しなければ再帰処理を終了
				if (!entity_record)
				{
					return;
				}

				Matrix4 current_world_matrix = parent_world_matrix;
				if(auto* child_record = transform_data_set.FindMutable(entity_id))
				{
					current_world_matrix = parent_world_matrix * child_record->local.GetModelMatrix();
					child_record->world_matrix = current_world_matrix;
				}

				for(auto& child_id : entity_record->children_ids)
				{
					self(self, child_id, current_world_matrix);
				}
			};

			// ルートエンティティから再帰的にWorldMatrixを更新
			for(auto& [entity_id, entity_record] : entity_registry.GetAll())
			{
				if(entity_record.parent_id == UUID::GetNil())
				{
					update_recursive(update_recursive, entity_id, Matrix4(1.0f));
				}
			}
		});
	}
}