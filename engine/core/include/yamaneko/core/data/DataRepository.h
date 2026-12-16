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

/// @file DataRepository.h
/// データセットを管理するクラスの宣言。

#pragma once
#include <concepts>
#include <cstdint>
#include <memory>
#include <typeindex>
#include <unordered_map>
#include "yamaneko/core/UUID.h"
#include "yamaneko/core/data/DataSet.h"
#include "yamaneko/core/debug/Log.h"
#include "yamaneko/core/main/ExecutionPipline.h"

namespace yamaneko_engine {
	enum class DataAccessMode {
		ReadWrite,
		ReadOnly,
		Locked
	};

	/// @brief データセットを管理するクラス
	/// @note ここで管理されるDataSetは、基本的に型ごとのシングルトンとして扱います。@n
	/// 実際のデータはDataSet派生型に配列として所持することを想定しています。
	class DataRepository {
	public:
		DataRepository() = default;
		~DataRepository() = default;

		// コピーコンストラクタとコピー代入演算子を削除して、インスタンスのコピーを禁止します。
		DataRepository(const DataRepository&) = delete;
		DataRepository& operator=(const DataRepository&) = delete;

		// 登録・管理API

		/// @brief データセットを登録します。
		/// @tparam ...Args 登録したいデータセットのコンストラクタに渡すパラメータセットの型です。
		/// @tparam T 登録するデータセットの型。DataSetを継承している必要があります。
		/// @param ...args 登録したいデータセットのコンストラクタに渡すパラメータセットの値です。
		/// @return 登録されたデータセットの参照
		template<std::derived_from<DataSet> T, typename... Args>
		T& Register(Args&&... args);

		/// @brief データセットの登録を解除します。
		/// @tparam ...Args 登録解除したいデータセットのコンストラクタに渡すパラメータセットの型です。
		/// @tparam T 登録解除するデータセットの型。DataSetを継承している必要があります。
		/// @param ...args 登録解除したいデータセットのコンストラクタに渡すパラメータセットの値です。
		template<std::derived_from<DataSet> T, typename... Args>
		void Unregister(Args&&... args);

		/// @brief データセットが登録されているかどうかを確認します。
		/// @tparam ...Args 登録確認したいデータセットのコンストラクタに渡すパラメータセットの型です。
		/// @tparam T 登録確認するデータセットの型。DataSetを継承している必要があります。
		/// @param ...args 登録確認したいデータセットのコンストラクタに渡すパラメータセットの値です。
		/// @return 登録されている場合はtrue、そうでない場合はfalse
		template<std::derived_from<DataSet> T, typename... Args>
		bool Has(Args&&... args) const;

		// Query API

		/// @brief DataSet から指定した派生型の要素を取得できるか試みます。
		/// @tparam T 取得対象の型。DataSet から派生した型である必要があります。
		/// @return 指定した型の要素を指すポインターを返します。取得できない場合は nullptr を返します。
		template<std::derived_from<DataSet> T>
		const T* TryGet() const;
		
		/// @brief 指定した型の要素を取得します。
		/// @tparam T 取得対象の型。DataSet から派生した型である必要があります。
		/// @return 指定した型の要素を指す参照を返します。取得できない場合は例外を投げます。
		template<std::derived_from<DataSet> T>
		const T& Get() const;

		// Command API

		/// @brief 指定した型の要素に対してコマンドを実行します。
		/// @tparam T 対象の型。DataSet から派生した型である必要があります。
		/// @tparam Func コマンド関数の型。
		/// @param command_func 実行するコマンド関数。
		/// @return コマンドの実行に成功した場合は true、失敗した場合は false。
		template<std::derived_from<DataSet> T, typename Func>
		bool Write(Func&& command_func);

		// TODO: コマンドキューを実装

		// イベント通知

		/// @brief 指定されたエンティティが破棄されたことを通知します。
		/// @param entity_id 破棄されたエンティティの UUID。
		void NotifyEntityDestroyed(const UUID& entity_id);

		/// @brief すべてをクリアします。
		void ClearAll();

		/// @brief データアクセスモードを設定します。
		/// @param mode 設定するデータアクセスモード。
		void SetAccessMode(DataAccessMode mode);

		/// @brief データアクセスモードを取得します。
		/// @return 現在のデータアクセスモード。
		DataAccessMode GetAccessMode() const;

		/// @brief 実行フェーズが変更されたことを通知します。
		void OnPhaseChanged(ExecutionPhase phase);

	private:
		std::unordered_map < std::type_index, DataSet* > data_sets_;
		DataAccessMode access_mode_ = DataAccessMode::ReadWrite;
	};
}
