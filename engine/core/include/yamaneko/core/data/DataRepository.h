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
#include "yamaneko/core/data/EntityRegistry.h"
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

		// Entity管理API

		/// @brief エンティティレジストリへの読み取り専用参照を取得します。
		/// @return 内部の `EntityRegistry` への `const` 参照。
		const EntityRegistry& GetEntities() const { return entity_registry_; }

		/// @brief 名前とタグを指定して新しいエンティティを作成します。
		/// @param name 作成するエンティティの名前です。
		/// @param tag エンティティに関連付けるタグです。
		/// @return 作成されたエンティティの UUID を返します。
		UUID CreateEntity(const std::string& name, const std::string& tag);

		/// @brief 指定された UUID のエンティティを破棄します。
		/// @param entity_id 破棄対象のエンティティを識別する UUID です。
		/// @return エンティティの破棄に成功した場合は true、それ以外の場合は false を返します。
		bool DestroyEntity(const UUID& entity_id);

		// TODO: この関数は実行時にfalseが返る場合がある設計のため、後の対応でコマンドキューに登録するように変更する予定です。

		/// @brief DataRepository のアクセスモードを確認したうえでコマンドを実行するEntityデータの更新用関数です。
		/// @tparam Func 実行コマンドの型。関数オブジェクト、ラムダ式、関数ポインタなどが使用できます。
		/// @param command_func 実行するコマンド関数。
		/// @return コマンドの実行に成功した場合は true、失敗した場合は false。
		template<typename Func>
		bool WriteEntities(Func&& command_func) {
			if(access_mode_ == DataAccessMode::ReadOnly) {
				LOG_ERROR("DataRepository", "Cannot write to entities in ReadOnly mode.");
				return false;
			}
			command_func(entity_registry_);
			return true;
		}

		// 登録・管理API

		/// @brief データセットを登録します。
		/// @tparam ...Args 登録したいデータセットのコンストラクタに渡すパラメータセットの型です。
		/// @tparam T 登録するデータセットの型。DataSetを継承している必要があります。
		/// @param ...args 登録したいデータセットのコンストラクタに渡すパラメータセットの値です。
		/// @return 登録されたデータセットの参照
		template<std::derived_from<DataSet> T, typename... Args>
		T& Register(Args&&... args) {
			std::type_index type_index(typeid(T));

			// 登録されている場合は警告を出して既存のデータセットを返す
			if (data_sets_.find(type_index) != data_sets_.end()) {
				LOG_WARNING("DataRepository", std::string("DataSet of type") + type_index.name() + " is already registered.");
				return *static_cast<T*>(data_sets_[type_index].get());
			}

			// 新しいデータセットを作成して登録
			auto new_data_set = std::make_unique<T>(std::forward<Args>(args)...);
			T* new_data_set_ptr = new_data_set.get();
			data_sets_[type_index] = std::move(new_data_set);

			return *new_data_set_ptr;
		}

		/// @brief データセットの登録を解除します。
		/// @tparam T 登録解除するデータセットの型。DataSetを継承している必要があります。
		template<std::derived_from<DataSet> T>
		void Unregister() {
			std::type_index type_index(typeid(T));
			auto it = data_sets_.find(type_index);
			if (it != data_sets_.end()) {
				data_sets_.erase(it);
			} else {
				LOG_WARNING("DataRepository", std::string("DataSet of type") + type_index.name() + " is not registered.");
			}
		}

		/// @brief データセットが登録されているかどうかを確認します。
		/// @tparam T 登録確認するデータセットの型。DataSetを継承している必要があります。
		/// @return 登録されている場合はtrue、そうでない場合はfalse
		template<std::derived_from<DataSet> T>
		bool Has() const {
			std::type_index type_index(typeid(T));
			return data_sets_.find(type_index) != data_sets_.end();
		}

		// Query API

		/// @brief DataSet から指定した派生型の要素を取得できるか試みます。
		/// @tparam T 取得対象の型。DataSet から派生した型である必要があります。
		/// @return 指定した型の要素を指すポインターを返します。取得できない場合は nullptr を返します。
		template<std::derived_from<DataSet> T>
		const T* TryGet() const {
			std::type_index type_index(typeid(T));
			auto it = data_sets_.find(type_index);
			if (it != data_sets_.end()) {
				return static_cast<const T*>(it->second.get());
			}
			return nullptr;
		}
		
		/// @brief 指定した型の要素を取得します。
		/// @tparam T 取得対象の型。DataSet から派生した型である必要があります。
		/// @return 指定した型の要素を指す参照を返します。取得できない場合は例外を投げます。
		template<std::derived_from<DataSet> T>
		const T& Get() const {
			const T* data_set = TryGet<T>();
			if (!data_set) {
				LOG_ERROR("DataRepository", std::string("DataSet of type") + typeid(T).name() + " is not registered.");
				throw std::runtime_error("DataSet not registered");
			}
			return *data_set;
		}

		// Command API

		/// @brief 指定した型の要素に対してコマンドを実行します。
		/// @tparam T 対象の型。DataSet から派生した型である必要があります。
		/// @tparam Func コマンド関数の型。
		/// @param command_func 実行するコマンド関数。
		/// @return コマンドの実行に成功した場合は true、失敗した場合は false。
		template<std::derived_from<DataSet> T, typename Func>
		bool Write(Func&& command_func) {
			if(access_mode_ == DataAccessMode::ReadOnly) {
				LOG_ERROR("DataRepository", std::string("Cannot write to DataSet of type") + typeid(T).name() + " in ReadOnly mode.");
				return false;
			}

			T* data_set = const_cast<T*>(TryGet<T>());
			if (!data_set) {
				LOG_ERROR("DataRepository", std::string("DataSet of type") + typeid(T).name() + " is not registered.");
				return false;
			}
			command_func(*data_set);
			return true;
		}

		// TODO: コマンドキューを実装

		// イベント通知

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
		/// @brief 指定されたエンティティが破棄されたことを通知します。
		/// @param entity_id 破棄されたエンティティの UUID。
		void NotifyEntityDestroyed(const UUID& entity_id);

		EntityRegistry entity_registry_;
		std::unordered_map<std::type_index, std::unique_ptr<DataSet>> data_sets_;
		DataAccessMode access_mode_ = DataAccessMode::ReadWrite;
	};
}
