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

/// @file DomainService.h
/// ドメインサービスクラスの宣言。

#pragma once
#include "yamaneko/core/data/DataRepository.h"

namespace yamaneko_engine {
	/// @brief 状態を持たずにロジックのみを実行するドメインサービスの基底クラス
	/// @note このクラスはcoreのみを用いてアプリケーションを構築する場合の利用を想定しています。@n
	/// データを横断した処理を記述する場合に便利です。
	class DomainService {
	public:
		explicit DomainService(DataRepository& repository)
			: repository_(repository) {}
		virtual ~DomainService() = default;

		// コピーコンストラクタとコピー代入演算子を削除して、インスタンスのコピーを禁止します。
		DomainService(const DomainService&) = delete;
		DomainService& operator=(const DomainService&) = delete;

		virtual void OnInitialize() {};
		virtual void OnFixedUpdate(float delta_time) {};
		virtual void OnUpdate(float delta_time) {};
		virtual void OnLateUpdate(float delta_time) {};
		virtual void OnShutdown() {};

	protected:
		DataRepository& GetRepository() { return repository_; }
		const DataRepository& GetRepository() const { return repository_; }

	private:
		DataRepository& repository_;
	};
}