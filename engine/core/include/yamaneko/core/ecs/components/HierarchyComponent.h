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

/// @file HierarchyComponent.h
/// ECSにおけるエンティティの階層情報を表すコンポーネントの宣言。

#pragma once
#include <entt/entt.hpp>
#include <vector>

namespace yamaneko_engine {
	/// @brief ECSにおけるエンティティの階層情報を表すコンポーネント
	struct HierarchyComponent {
		::entt::entity parent_id = ::entt::null;
		std::vector<::entt::entity> children_ids;
	};
}
