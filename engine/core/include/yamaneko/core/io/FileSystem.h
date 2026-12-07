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

/// @file FileSystem.h
/// ファイルの読み書き及びユーティリティに関するクラスの宣言。

#pragma once

#include <string>
#include <vector>
#include <fstream>
#include <sstream>

namespace yamaneko_engine::FileSystem {
	/* text read/write */
	
	/// @brief 指定されたパスのファイルを文字列として取得する
	/// @param path 取得するファイルのパス
	/// @return ファイル中身の文字列
	std::string ReadAllText(const std::string& path);
	
	/// @brief 指定されたパスのファイルに文字列を書き込む
	/// @param path 書き込むファイルのパス
	/// @param text 書き込む内容
	/// @return 書き込みが成功したかどうか
	bool WriteAllText(const std::string& path, const std::string& text);

	/// @brief 指定されたパスのファイルの末尾に文字列を書き込む
	/// @param path 書き込むファイルのパス
	/// @param text 書き込む内容
	/// @return 書き込みが成功したかどうか
	bool AppendText(const std::string& path, const std::string& text);

	/* binary read/write */

	/// @brief 指定されたパスのファイルをバイトとして取得する
	/// @param path 取得するファイルのパス
	/// @return ファイル内容のバイト配列
	std::vector<char> ReadAllBytes(const std::string& path);

	/// @brief 指定されたパスのファイルにバイトを書き込む
	/// @param path 書き込むファイルのパス
	/// @param bytes 書き込む内容
	/// @return 書き込みに成功したかどうか
	bool WriteAllBytes(const std::string& path, const std::vector<char>& bytes);

	/* utility */

	/// @brief 指定されたパスのファイルが存在するか確認する
	/// @param path 調べるファイル
	/// @return 存在するか
	bool IsExists(const std::string& path);
}
