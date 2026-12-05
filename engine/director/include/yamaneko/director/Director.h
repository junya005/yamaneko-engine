/// <file>Director.h</file>
/// <summary>
/// エンジンのディレクション機能のエントリー処理を登録するクラスの宣言。
/// </summary>
/// <remarks>
/// Copyright (c) 2026 junya005
///
/// https://github.com/junya005/yamaneko-engine
/// </remarks>

#pragma once
#include <memory>
#include "yamaneko/core/main/ExecutionPipline.h"

namespace yamaneko_engine::director {
	class Director {
	public:
		Director();
		~Director();

		Director(const Director&) = delete;
		Director& operator=(const Director&) = delete;

		void AttachToExecutionPipline(ExecutionPipline& execution_pipline);

	private:
		struct Impl;
		std::unique_ptr<Impl> impl_;
	};
}

