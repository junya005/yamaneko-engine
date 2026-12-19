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

/// @file TransformDomainService.h
/// トランスフォームドメインサービスクラスの宣言。

#pragma once
#include "yamaneko/core/data/DomainService.h"
#include "yamaneko/core/data/primitive/TransformDataSet.h"

namespace yamaneko_engine 
{
	/// @brief トランスフォームドメインサービスクラス
	/// @note TransformDataSetの操作を行うサービスクラスです。
	class TransformDomainService : public DomainService
	{
	public:		
		TransformDomainService(DataRepository& repository)
			: DomainService(repository) 
		{

		}
		~TransformDomainService() override = default;

		void SetPosition(const UUID& entity_id, const Vector3& position);
		void SetRotation(const UUID& entity_id, const Quaternion& rotation);
		void SetScale(const UUID& entity_id, const Vector3& scale);
		void UpdateWorldMatrices();
	};
}