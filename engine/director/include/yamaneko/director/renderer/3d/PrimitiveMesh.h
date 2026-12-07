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

/// @file PrimitiveMesh.h
/// エンジンのビルトインメッシュを生成する関数の宣言。

#pragma once

#include <vector>
#include "yamaneko/director/renderer/3d/Vertex.h"

/// @brief 基本的な図形のメッシュデータを生成する関数群を提供する名前空間です。
namespace yamaneko_engine::director::PrimitiveMesh {
	/// @brief キューブのメッシュデータを生成し、頂点配列とインデックス配列に書き込みます。
	/// @param vertices 生成されたキューブの頂点データを格納する配列への参照です。
	/// @param indices 生成されたキューブのインデックスデータを格納する配列への参照です。
	void GenerateCube(std::vector<Vertex>& vertices, std::vector<unsigned int>& indices);

	/// @brief UV球の頂点データとインデックスデータを生成します。
	/// @param vertices 生成した頂点を格納する配列への参照です。
	/// @param indices 生成したインデックスを格納する配列への参照です。
	/// @param radius 球の半径です。既定値は 0.5f です。
	/// @param sectorCount 経度方向の分割数です。値を大きくすると横方向の滑らかさが増します。既定値は 36 です。
	/// @param stackCount 緯度方向の分割数です。値を大きくすると縦方向の滑らかさが増します。既定値は 18 です。
	void GenerateUVSphere(
		std::vector<Vertex>& vertices, 
		std::vector<unsigned int>& indices, 
		float radius = 0.5f, unsigned int 
		sectorCount = 36, 
		unsigned int stackCount = 18
	);

	/// @brief 平面メッシュの頂点データとインデックスデータを生成します。
	/// @param vertices 生成した頂点を格納する `Vertex` 配列への参照です。
	/// @param indices 生成したインデックスを格納する符号なし整数配列への参照です。
	void GeneratePlane(std::vector<Vertex>& vertices, std::vector<unsigned int>& indices);
}
