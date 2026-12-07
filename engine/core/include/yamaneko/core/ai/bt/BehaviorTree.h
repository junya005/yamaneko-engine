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

/// @file BehaviorTree.h
/// BTに必要なクラス、構造体、列挙子等の宣言。

#pragma once
#include <vector>
#include <deque>
#include "BTBlackBoard.h"

using namespace std;

namespace yamaneko_engine::ai {
	/// @brief BTのノードの状態を表す列挙子。
	enum class BTStatus {
		kInvalid,	// 無効
		kSuccess,	// 成功
		kFailure,	// 失敗
		kRunning,	// 実行中
		kAborted	// 中断
	};

	struct BTContext{
	public:
		BTBlackBoard* blackboard;
		float delta_time;
	};

	class BTBehavior {
	protected:
		/// @brief 最初の呼び出しの直前に一度だけ呼び出される初期化処理です。
		virtual void OnInitialize(){}

		/// @brief 動作ツリーが実行されるたびに呼び出される更新処理です。実行ステータスによって終了されたことが通知するまで続きます。
		virtual BTStatus Update(BTContext& context) = 0;

		/// @brief 前回の更新処理が終了したことが通知されると一度だけ呼び出される終了処理です。
		virtual void OnTerminate(BTStatus status) {}
	private:
		BTStatus status_;
	public:
		BTBehavior() : status_(BTStatus::kInvalid) {}
		virtual ~BTBehavior() = default;
		
		BTStatus Tick(BTContext& context) {
			// 初期化処理
			if (status_ != BTStatus::kRunning) { 
				OnInitialize(); 
			}

			// 更新処理
			status_ = Update(context);

			// 終了処理
			if (status_ != BTStatus::kRunning) { 
				OnTerminate(status_);
			};

			return status_;
		}

		void Abort() {
			if (status_ == BTStatus::kRunning) {
				OnTerminate(BTStatus::kAborted);
				status_ = BTStatus::kAborted;
			}
		}

		void Reset() 
		{
			if (IsRunning()) Abort();
			status_ = BTStatus::kInvalid;
		}

		bool IsTerminated() const { return status_ == BTStatus::kFailure || 
											status_ == BTStatus::kSuccess || 
											status_ == BTStatus::kAborted; }
		bool IsRunning() const { return status_ == BTStatus::kRunning; }
		BTStatus GetStatus() const { return status_; }
	};

	class BTDecorator : public BTBehavior {
	protected:
		BTBehavior* child_;
	public:
		BTDecorator(BTBehavior* child) : child_(child){}
	};

	class BTComposite : public BTBehavior {
	public: 		
		/// @brief 子ビヘイビアを内部の子リストに追加します。
		/// @param child 追加する子ビヘイビアへのポインタです。
		void AddChild(BTBehavior* child) {
			children_.push_back(child);
		}

		/// @brief 子ノードのリストから、指定した子ノードを見つけて削除します。
		/// @param child 削除対象の子ノードへのポインタです。
		void RemoveChild(BTBehavior* child) {
			for(auto it = children_.begin(); it != children_.end(); ++it) {
				if(*it == child) {
					children_.erase(it);
					break;
				}
			}
		}

		/// @brief 内部の子ノードリストをすべてクリアします。
		void ClearChildren() {
			children_.clear();
		}
	protected:
		typedef deque<BTBehavior*> BTBehaviors;
		BTBehaviors children_;
	};

	class BTSequence : public BTComposite { 
	protected:
		BTBehaviors::iterator current_child_;
		virtual void OnInitialize() override {
			current_child_ = children_.begin();
		}

		virtual BTStatus Update(BTContext& context) override {
			if (children_.empty()) return BTStatus::kSuccess;

			// 子ノードが実行中であると示すまで、処理し続けます
			while (true) {
				BTStatus status = (*current_child_)->Tick(context);
					
				// 子プロセスが実行中、失敗のどちらでも同じ処理を行います
				if (status != BTStatus::kSuccess) return status;

				// 末尾に到達した場合は、成功として終了します
				++current_child_;
				if(current_child_ == children_.end()) {
					return BTStatus::kSuccess;
				}
			}
			return BTStatus::kInvalid;	// ここには到達しないはずです
		}
	};

	class BTFilter : public BTSequence {
	public:
		BTFilter() = default;

		void AddCondition(BTBehavior* condition) {
			children_.push_front(condition);
		}

		void AddAction(BTBehavior* action) {
			children_.push_back(action);
		}
	};

	class BTSelector : public BTComposite {
	protected:
		BTBehaviors::iterator current_child_;

		virtual void OnInitialize() override {
			current_child_ = children_.begin();
		}

		virtual BTStatus Update(BTContext& context) override {
			if (children_.empty()) return BTStatus::kFailure;

			while (true) {
				BTStatus status = (*current_child_)->Tick(context);
				if (status != BTStatus::kFailure) return status;

				++current_child_;
				if(current_child_ == children_.end()) {
					return BTStatus::kFailure;
				}
			}
		}
	};

	class BTParallel : public BTComposite {
	public:
		enum Policy {
			RequireOne, // 1つの子ノードが成功すれば成功
			RequireAll  // 全ての子ノードが成功すれば成功
		};
		BTParallel(Policy success_policy, Policy failure_policy)
			: success_policy_(success_policy), failure_policy_(failure_policy) {
		}

	private:
		Policy success_policy_;
		Policy failure_policy_;

	protected:
		virtual void OnInitialize() override {
			for(auto it: children_) {
				BTBehavior& behavior = *it;
				behavior.Reset();
			}
		}

		virtual BTStatus Update(BTContext& context) override {
			size_t i_success_count = 0, i_failure_count = 0;
			for(auto it: children_) {
				BTBehavior& behavior = *it;
				if (!behavior.IsTerminated()) behavior.Tick(context);
				if (behavior.GetStatus() == BTStatus::kSuccess) {
					i_success_count++;
					if (success_policy_ == RequireOne) 
						return BTStatus::kSuccess;
				} 
				if (behavior.GetStatus() == BTStatus::kFailure) {
					i_failure_count++;
					if (failure_policy_ == RequireOne) 
						return BTStatus::kFailure;
				}
			}

			if(failure_policy_ == RequireAll && i_failure_count == children_.size()) 
				return BTStatus::kFailure;
			
			if(success_policy_ == RequireAll && i_success_count == children_.size()) 
				return BTStatus::kSuccess;

			return BTStatus::kRunning;
		}

		virtual void OnTerminate(BTStatus status) override {
			for(auto it: children_) {
				BTBehavior& behavior = *it;
				if(behavior.IsRunning()) behavior.Abort();
			}
		}
	};

	struct BTMonitor : public BTParallel {
	public:
		BTMonitor(Policy success_policy, Policy failure_policy)
			: BTParallel(success_policy, failure_policy) {
		}

		void AddCondition(BTBehavior* condition) {
			children_.push_front(condition);
		}

		void AddAction(BTBehavior* action) {
			children_.push_back(action);
		}
	};
}
