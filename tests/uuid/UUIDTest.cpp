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

/// @file UUIDTest.cpp
/// UUID クラスのテストを実装。

#include "yamaneko/core/UUID.h"
#include <gtest/gtest.h>

TEST(UUIDTest, UUIDIsNil) {
	yamaneko_engine::UUID nilUuid = yamaneko_engine::UUID::GetNil();
	EXPECT_TRUE(nilUuid.IsNil());
}

TEST(UUIDTest, UUIDGenerate) {
	yamaneko_engine::UUID uuid = yamaneko_engine::UUID::Generate();
	EXPECT_FALSE(uuid.IsNil());
}

TEST(UUIDTest, UUIDToStringAndFromString) {
	yamaneko_engine::UUID uuid = yamaneko_engine::UUID::Generate();
	std::string uuidStr = uuid.ToString();
	yamaneko_engine::UUID parsedUuid = yamaneko_engine::UUID::FromString(uuidStr);
	EXPECT_EQ(uuid, parsedUuid);
}