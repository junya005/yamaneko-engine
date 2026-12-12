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

/// @file UUID.cpp
/// UUID を管理するクラスの実装。

#include "yamaneko/core/UUID.h"
#include <sodium.h>
#include <regex>

namespace yamaneko_engine {
	// RFC 9562 UUID version 4 に基づいて実装
	// 参考: https://www.rfc-editor.org/info/rfc9562/#section-5.4

	/// @brief UUIDを生成します。
	/// @return 生成されたUUID
	/// @note 乱数生成にはCSPRNG(libsodiumライブラリ)を使用しています。
	UUID UUID::Generate() {
		UUID uuid = UUID();
		randombytes_buf(uuid.bytes.data(), uuid.bytes.size());

		// バージョンとバリアントの設定
		uuid.bytes[6] = (uuid.bytes[6] & 0b0000'1111) | 0b0100'0000;
		uuid.bytes[8] = (uuid.bytes[8] & 0b0011'1111) | 0b1000'0000;
		return uuid;
	}

	/// @brief UUIDを16進数の文字列に変換します。
	/// @return 16進数表記(8-4-4-4-12)の文字列
	std::string UUID::ToString() const {
		constexpr char kHexChars[] = "0123456789abcdef";
		
		// 初期値はハイフンで埋める
		std::string result(36, '-');

		// 文字列用のインデックス
		std::size_t strIndex = 0;
		
		for(std::size_t i = 0; i < bytes.size(); ++i) {
			// 4, 6, 8, 10 バイト目の前はハイフンのためスキップ
			if(i == 4 || i == 6 || i == 8 || i == 10) {
				++strIndex;
			}

			const uint8_t byte = bytes[i];

			// 上位4ビットを右シフトで取り出して変換
			result[strIndex++] = kHexChars[(byte >> 4) & 0b0000'1111];
			// 下位4ビットをマスクで取り出して変換
			result[strIndex++] = kHexChars[byte & 0b0000'1111];
		}

		return result;
	}

	/// @brief 16進数の文字を4ビットの値に変換します。
	/// @param c 16進数の文字
	/// @return 4ビットの値（無効な文字の場合は0xFFを返却）
	inline uint8_t HexToNibble(char c) {
		// ASCIIコードを利用して、'0'-'9', 'a'-'f', 'A'-'F' の範囲で変換
		if (c >= '0' && c <= '9') return static_cast<uint8_t>(c - '0');
		if (c >= 'a' && c <= 'f') return static_cast<uint8_t>(c - 'a' + 10);
		if (c >= 'A' && c <= 'F') return static_cast<uint8_t>(c - 'A' + 10);

		return 0xFF;
	}

	/// @brief 16進数の文字列からUUIDを生成します。
	/// @param str 16進数表記(8-4-4-4-12)の文字列
	/// @return 生成されたUUID
	UUID UUID::FromString(const std::string_view str) {
		// 与えられた文字列の長さをチェック
		if (str.size() != 36) {
			throw std::invalid_argument("Invalid UUID string length");
		}

		// 与えられた文字列のフォーマットを正規表現でチェック
		std::regex uuidRegex(R"(([0-9a-f]{8})-([0-9a-f]{4})-(4[0-9a-f]{3})-([0-9a-f]{4})-([0-9a-f]{12}))");
		if(!std::regex_match(str.begin(), str.end(), uuidRegex)) {
			throw std::invalid_argument("Invalid UUID string format");
		}

		UUID uuid = UUID();
		std::size_t byteIndex = 0;

		// 柔軟な文字列調査を行うために、indexの加算はループ内で行う
		for (std::size_t i = 0; i < str.size(); ) {
			// ハイフンの場合はスキップする
			if(str[i] == '-') {
				++i;
				continue;
			}

			// 上位4ビットと下位4ビット（2文字分）を取得
			const uint8_t high = HexToNibble(str[i++]);
			const uint8_t low = HexToNibble(str[i++]);

			// 無効な16進数文字が含まれている場合は例外を投げる
			if(high == 0xFF || low == 0xFF) {
				throw std::invalid_argument("Invalid hex character in UUID string");
			}

			// 上位4ビットと下位4ビットを結合して1バイトに変換
			uuid.bytes[byteIndex++] = static_cast<uint8_t>((high << 4) | low);
		}
		return uuid;
	}
}