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

/// @file ExecutionPipline.h
/// アプリケーションの実行パイプラインを操作するためのクラスの宣言。

#pragma once
#include <cstdint>
#include <memory>
#include <functional>
#include <string>
#include <array>
#include "yamaneko/core/time/Time.h"

namespace yamaneko_engine {
	/// @brief アプリケーションの各実行フェーズを表す列挙型。
	enum class ExecutionPhase : uint8_t {
		Initialize,
		BeginFrame,
		FixedUpdate,
		Update,
		LateUpdate,
		Render,
		Present,
		EndFrame,
		Shutdown
	};

	/// @brief 全てのパイプラインを連番取得します
	/// @return ExecutionPhase の配列
	/// @note この関数は、アプリケーションの実行フェーズを順番に取得するために使用されます。
	inline std::array<ExecutionPhase, 9> GetExecutionPhases() {
		return {
			ExecutionPhase::Initialize,
			ExecutionPhase::BeginFrame,
			ExecutionPhase::FixedUpdate,
			ExecutionPhase::Update,
			ExecutionPhase::LateUpdate,
			ExecutionPhase::Render,
			ExecutionPhase::Present,
			ExecutionPhase::EndFrame,
			ExecutionPhase::Shutdown
		};
	}

	/// @brief フレーム内で実行されるフェーズの連番取得のためのメソッド
	/// @return ExecutionPhase の配列
	/// @note フレーム実行でのフェーズを一度に処理するために使用しています。
	inline std::array<ExecutionPhase, 7> GetExecutionPhasesInFrame() {
		return {
			ExecutionPhase::BeginFrame,
			ExecutionPhase::FixedUpdate,
			ExecutionPhase::Update,
			ExecutionPhase::LateUpdate,
			ExecutionPhase::Render,
			ExecutionPhase::Present,
			ExecutionPhase::EndFrame
		};
	}

	/// @brief 実行パイプラインに登録されるタスクのコールバック関数の型。
	using PipelineCallback = std::function<void(float delta_time)>;

	/// @brief 実行フェース間の切り替え時に呼び出されるコールバック関数の型。
	using PhaseChangedCallback = std::function<void(ExecutionPhase phase)>;

	/// @brief ExecutionPipline は、フェーズごとにタスクを登録・実行し、実行ループの進行と停止要求を管理するクラスです。
	class ExecutionPipline {
	public:
		ExecutionPipline();
		~ExecutionPipline();

		// コピーコンストラクタとコピー代入演算子を削除して、インスタンスのコピーを禁止します。
		ExecutionPipline(const ExecutionPipline&) = delete;
		ExecutionPipline& operator=(const ExecutionPipline&) = delete;

		/// @brief 指定した実行フェーズにタスクを登録します。
		/// @param phase タスクを登録する実行フェーズです。
		/// @param name タスク名です。
		/// @param priority タスクの優先度です。
		/// @param callback タスク実行時に呼び出されるコールバック関数です。
		void RegisterTask(ExecutionPhase phase, std::string name, int priority, PipelineCallback callback);

		/// @brief 指定された実行フェーズを処理します。
		/// @param phase 実行するフェーズを指定します。
		/// @param delta_time 前回の更新からの経過時間（秒）を指定します。
		void ExecutePhase(ExecutionPhase phase, float delta_time = 0.0f);

		/// @brief フレーム単位で実行します。
		/// ExecutionPhase::BeginFrame から ExecutionPhase::EndFrame までのフェーズを順に実行します。
		/// @param delta_time デルタタイム（Applicationで計算し譲渡）
		void Step(float delta_time);

		/// @brief パイプラインの実行を停止する要求を出します。
		void RequestShutdown();

		/// @brief パイプラインが実行中かどうかを返します。
		/// @return パイプラインが実行中であれば true、それ以外の場合は false を返します。
		bool IsRunning() const;

		/// @brief フェーズ変更時に呼び出されるコールバック関数を登録します。
		/// @param callback ここに指定した関数がフェーズ変更時に呼び出されます。
		/// @note 登録された関数は、あくまでフェーズ切り替えの通知による実行になるため、@n
		/// フェーズ変更時に実行されるタスクの順序やタイミングは保証されません。
		void RegisterPhaseChangedCallback(PhaseChangedCallback callback);

	private:
		struct Impl;
		std::unique_ptr<Impl> impl_;
	};
}
