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

/// @file Random.cpp
/// 乱数生成に関する関数の実装。

#include "yamaneko/core/math/Random.h"
#include <random>

namespace yamaneko_engine::Random {
	namespace {
		std::random_device rd;
		std::mt19937 engine;
	}

	void Initialize(int seed){
		if (seed == -1) {
			engine = std::mt19937(rd());
			return;
		}

		engine = std::mt19937(seed);
	}

	int Range(int a, int b) {
		std::uniform_int_distribution<int> dist(a, b);
		return dist(engine);
	}

	float Range(float a, float b) {
		std::uniform_real_distribution<float> dist(a, b);
		return dist(engine);
	}

	double Range(double a, double b) {
		std::uniform_real_distribution<double> dist(a, b);
		return dist(engine);
	}
}