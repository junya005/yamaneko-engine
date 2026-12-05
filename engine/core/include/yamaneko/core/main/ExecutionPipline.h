/// <file>ExecutionPipline.h</file>
/// <summary>
/// アプリケーションの実行パイプラインを操作するためのクラスの宣言。
/// </summary>
/// <remarks>
/// Copyright (c) 2026 junya005
///
/// https://github.com/junya005/yamaneko-engine
/// </remarks>

#pragma once
#include <cstdint>
#include <memory>
#include <functional>
#include <string>
#include <array>
#include "yamaneko/core/time/Time.h"

namespace yamaneko_engine {
	/// <summary>
	/// アプリケーションの各実行フェーズを表す列挙型。
	/// </summary>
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

	// パイプラインの連番取得のためのメソッド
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

	// フレーム内で実行されるフェーズの連番取得のためのメソッド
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

	/// <summary>
	/// 実行パイプラインに登録されるタスクのコールバック関数の型。
	/// </summary>
	using PipelineCallback = std::function<void(float delta_time)>;

	/// <summary>
	/// ExecutionPipline は、フェーズごとにタスクを登録・実行し、実行ループの進行と停止要求を管理するクラスです。
	/// </summary>
	class ExecutionPipline {
	public:
		ExecutionPipline();
		~ExecutionPipline();

		// コピーコンストラクタとコピー代入演算子を削除して、インスタンスのコピーを禁止します。
		ExecutionPipline(const ExecutionPipline&) = delete;
		ExecutionPipline& operator=(const ExecutionPipline&) = delete;

		/// <summary>
		/// 指定した実行フェーズにタスクを登録します。
		/// </summary>
		/// <param name="phase">タスクを登録する実行フェーズです。</param>
		/// <param name="name">タスク名です。</param>
		/// <param name="priority">タスクの優先度です。</param>
		/// <param name="callback">タスク実行時に呼び出されるコールバック関数です。</param>
		void RegisterTask(ExecutionPhase phase, std::string name, int priority, PipelineCallback callback);

		/// <summary>
		/// 指定された実行フェーズを処理します。
		/// </summary>
		/// <param name="phase">実行するフェーズを指定します。</param>
		/// <param name="delta_time">前回の更新からの経過時間（秒）を指定します。</param>
		void ExecutePhase(ExecutionPhase phase, float delta_time = 0.0f);

		/// <summary>
		/// フレーム単位で実行します。
		/// ExecutionPhase::BeginFrame から ExecutionPhase::EndFrame までのフェーズを順に実行します。
		/// </summary>
		/// <param name="delta_time">デルタタイム（Applicationで計算し譲渡）</param>
		void Step(float delta_time);

		/// <summary>
		/// パイプラインの実行を停止する要求を出します。
		/// </summary>
		void RequestShutdown();

		/// <summary>
		/// パイプラインが実行中かどうかを返します。
		/// </summary>
		/// <returns>パイプラインが実行中であれば true、それ以外の場合は false を返します。</returns>
		bool IsRunning() const;

	private:
		struct Impl;
		std::unique_ptr<Impl> impl_;
	};
}
