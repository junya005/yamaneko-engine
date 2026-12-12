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

/// @file Hash.h
/// ハッシュ関数群の宣言。

#pragma once
#include <string>

namespace yamaneko_engine {
	constexpr std::size_t kGoldenRatioReciprocal64 = 0x9e3779b97f4a7c15ULL; // 64ビットの黄金比の逆数

	/// @brief ハッシュ合成を行います。
	/// @tparam T ハッシュ値に更新する値の型
	/// @param seed ハッシュ値のシード
	/// @param value ハッシュ値に更新する値
	template<typename T>
	inline void HashCombine(std::size_t& seed, const T& value) {
		std::hash<T> hasher;
		// この式は、Boostライブラリのhash_combine関数に基づく。
		// ハッシュ衝突を減らすために、シード値を更新する際に黄金比の逆数を使用。
		seed ^= hasher(value) + kGoldenRatioReciprocal64 + (seed << 6) + (seed >> 2);
	}
}