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

/// @file FileSystem.cpp
/// ファイルの読み書き及びユーティリティに関するクラスの実装。

#pragma once

#include "yamaneko/core/io/FileSystem.h"
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
#include <print>

namespace yamaneko_engine::FileSystem {
	std::string ReadAllText(const std::string& path) {
		std::ifstream file(path);
		if (!file.is_open()) {
			return "";
		}
		std::stringstream buffer;
		buffer << file.rdbuf();
		return buffer.str();
	}

	bool WriteAllText(const std::string& path, const std::string& text) {
		std::ofstream file(path);
		if (!file.is_open()) {
			return false;
		}
		file << text;
		return true;
	}

	bool AppendText(const std::string& path, const std::string& text) {
		std::ofstream file(path, std::ios::app);
		if (!file.is_open()) {
			return false;
		}
		file << text;
		return true;
	}

	std::vector<char> ReadAllBytes(const std::string& path) {
		std::ifstream file(path);
		if (!file.is_open()) {
			return std::vector<char>();
		}

		std::streamsize size = file.tellg();
		file.seekg(0, std::ios::beg);
		std::vector<char> buffer(size);

		if (file.read(buffer.data(), size)) {
			std::cout << size << " バイトの読み込みに成功しました。\n";
			// ここで buffer を使ってデータを処理
		}
		return buffer;
	}

	bool WriteAllBytes(const std::string& path, const std::vector<char>& bytes) {
		std::ofstream file(path, std::ios::binary);
		if (!file.is_open()) {
			return false;
		}
		file.write(bytes.data(), bytes.size());
		return true;
	}

	bool IsExists(const std::string& path) {
		std::ifstream file(path);
		return file.is_open();
	}
}
