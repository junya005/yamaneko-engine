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

/// @file UUID.h
/// UUID を管理するクラスの宣言。

#pragma once
#include <array>
#include <string>
#include <string_view>
#include <functional>
#include <bit>
#include <compare>
#include "Hash.h"

namespace yamaneko_engine {
	/// @brief UUIDを表す構造体
	struct UUID {
		std::array<uint8_t, 16> bytes;

		UUID() = default;
	
		// 生成API
		
		/// @brief UUIDを生成します。
		/// @return 生成されたUUID
		static UUID Generate();

		/// @brief Nil UUID（すべてのバイトが 0 の UUID）を取得します。
		/// @return すべてのバイトが 0 のUUID
		static constexpr UUID GetNil() { return UUID{}; }


		// 状態確認API

		/// @brief オブジェクトが有効かどうかを判定します。
		/// @return Nil でない場合は `true`、Nil の場合は `false` を返します。
		constexpr bool IsValid() const { return !IsNil(); }
		
		/// @brief UUID が nil（すべてのバイトが 0）かどうかを判定します。
		/// @return すべてのバイトが 0 の場合は true、それ以外の場合は false を返します。
		constexpr bool IsNil() const {
		for (const auto byte : bytes) {
				if (byte != 0) {
					return false;
				}
			}
			return true;
		}
		
		/// @brief UUID が有効かどうかを判定するための暗黙的な変換演算子。
		/// @return 有効なUUIDの場合はtrue、無効なUUIDの場合はfalseを返します。
		/// @note この演算子を使用することで、UUIDオブジェクトを条件式で直接評価できます。
		/// @code
		/// if(uuid){ // uuid有効時の処理 }
		/// if(!uuid){ // uuid無効時の処理 }
		/// @endcode
		explicit constexpr operator bool() const noexcept { return IsValid(); }

		/// @brief UUID比較用の三方向比較演算子
		/// @param other 比較対象のUUID
		/// @return 比較結果
		constexpr auto operator<=>(const UUID& other) const noexcept = default;
		
		// 取得API

		/// @brief UUIDを16進数の文字列に変換します。
		/// @return 16進数表記(8-4-4-4-12)の文字列
		std::string ToString() const;

		/// @brief UUID の文字列表現から UUID オブジェクトを生成します。
		/// @param str 変換元となる UUID 文字列です。
		/// @return 入力文字列から変換された UUID です。
		static UUID FromString(const std::string_view str);
	};
}

/// @brief UUIDをハッシュ化するためのstd::hashの特殊化
/// @tparam UUID UUID構造体
/// @note この関数はunordered_mapやunordered_setでUUIDをキーとして使用するために必要です。
template<>
struct std::hash<yamaneko_engine::UUID> {
	std::size_t operator()(const yamaneko_engine::UUID& uuid) const noexcept {
		struct UUIDParts {
			int64_t high;
			int64_t low;
		};
		const auto [high, low] = std::bit_cast<UUIDParts>(uuid.bytes);

		std::size_t seed = 0;
		yamaneko_engine::HashCombine(seed, high);
		yamaneko_engine::HashCombine(seed, low);
		return seed;
	}
};

