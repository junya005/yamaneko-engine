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

/// @file Random.h
/// 乱数生成に関する関数の宣言。

#pragma once

#include <random>

namespace yamaneko_engine::Random {
	void Initialize(int seed = -1);
	int Range(int a, int b);
	float Range(float a, float b);
	double Range(double a, double b);
}