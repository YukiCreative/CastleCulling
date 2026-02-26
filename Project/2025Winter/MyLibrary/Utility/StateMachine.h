#pragma once
#include <memory>
#include <functional>
#include "MyLibrary/Utility/Game.h"
#include "MyLibrary/Time/TimeScale.h"
#include <cassert>
#include <iterator>

template<typename T>
class StateMachine;
template<typename T>
class StateEvent;

// T:ステートマシンを使うクラス
template<typename T>
class StateNode
{
	friend StateMachine<T>;

	// StateMachineだけが扱えればいい関数
protected:

	void Init(std::weak_ptr<StateMachine<T>> machine, std::weak_ptr<T> parent)
	{
		m_machine = machine;
		m_parent = parent;
	}

	virtual void OnEntry () abstract;
	virtual void OnUpdate() abstract;
	virtual void OnLeave () abstract;

	// この状態が動き始めてどれくらい経ったか
	// 単位：TimeScaleが1.0の時のフレーム数
	const int GetFrame() const { return m_tick; }
	// 時間を進める
	void CountTime()
	{
		m_tick += 1.0f * TimeScale::GetInstance().GetTimeScale();
	}

	std::list<std::shared_ptr<StateEvent<T>>> GetEvents() const { return m_events; }
	// 丸ごと入れ替える
	// StateMachine内で使っている
	void SetEvents(std::list<std::shared_ptr<StateEvent<T>>> setEvents) { m_events = setEvents; }
	// 引数の要素のイベントを削除する
	void DiffEvents(std::list<std::shared_ptr<StateEvent<T>>> diffEvents)
	{
		m_events.sort();
		diffEvents.sort();
		// 元の配列の値をコピー
		auto temp = m_events;
		// こっちは消す
		m_events.clear();
		std::set_difference(temp.begin(), temp.end(), diffEvents.begin(), diffEvents.end(), std::back_inserter(m_events));
	}

	// バリデーションチェックあり
	// イベントを追加するときはこの関数を経由してください
	void AddEvent(std::shared_ptr<StateEvent<T>> addEvent)
	{
		if (addEvent->IsNoCondition())
		{
			assert(false && "条件が設定されていないイベントが追加されました");
			return;
		}
		if (addEvent->IsNoEvent())
		{
			assert(false && "実行する関数が設定されていないイベントが追加されました");
			return;
		}
		m_events.emplace_back(addEvent);
	}

protected:

	std::weak_ptr<StateMachine<T>> m_machine;
	std::weak_ptr<T> m_parent;
	std::list<std::shared_ptr<StateEvent<T>>> m_events;
	// タイムスケール1.0の時のフレーム数と考えていい
	// 時間を速めたり遅くしたりすると、その分の本来のフレーム数が帳尻合うように加算される
	float m_tick = 0.0f;
};

// T:ステートマシンを使うクラス
template<typename T>
class StateMachine : public std::enable_shared_from_this<StateMachine<T>>
{
public:

	void Init(std::weak_ptr<T> parent, std::shared_ptr<StateNode<T>> initState)
	{
		m_parent = parent;
		ChangeState(initState);
	}

	void Update()
	{
		m_nowState->OnUpdate();
		m_nowState->CountTime();

		UpdateStateEvent();
	}

	void UpdateStateEvent()
	{
		// ノードのイベント処理
		// ノードの内側でやると状態遷移したときに不具合が起こった
		auto nowStateEvents = m_nowState->GetEvents();
		// ノードが死んだかを確かめるための変数
		std::weak_ptr<StateNode<T>> beforeNode = m_nowState;

		if (nowStateEvents.empty()) return;

		std::list<std::shared_ptr<StateEvent<T>>> leaveEvent;

		for (auto& event : nowStateEvents)
		{
			if (event->Check())
			{
				event->DoEvent();

				// 状態遷移している可能性がある
				if (beforeNode.expired()) return;

				// イベントを残さない
				leaveEvent.emplace_back(event);
			}
			else
			{
				// 残す
			}
		}

		m_nowState->DiffEvents(leaveEvent);
	}

	void ChangeState(std::shared_ptr<StateNode<T>> nextState)
	{
		// nowStateが存在してたら
		if (m_nowState)
		{
			// 終了処理
			m_nowState->OnLeave();
		}

		m_nowState = nextState;
		m_nowState->Init(this->weak_from_this(), m_parent);
		m_nowState->OnEntry();
	}

private:

	std::weak_ptr<T> m_parent;
	std::shared_ptr< StateNode<T> > m_nowState;
};

// andかorか
enum class ConditionType
{
	AND,
	OR
};

// 条件と、それが満たされた時おこなう処理
// T:ステートの保持者
template<typename T>
class StateEvent
{
	friend StateNode<T>;
public:

	// 条件を追加
	void AddCondition(std::function<bool()> condition, const ConditionType type)
	{
		// これで自動的にCondition構造体が作られて追加される
		m_conditions.emplace_back(condition, type);
	}

	// 関数登録
	void SetEvent(std::function<void()> event)
	{
		m_event = event;
	}

	// 条件を満たしているか
	bool Check()
	{
		// 条件が空だった場合はfalseを返しておく
		if (m_conditions.empty()) return false;

		// 最初の条件を初期値に入れておく
		bool result = m_conditions.begin()->condition();
		for (auto& condition : m_conditions)
		{
			if (condition.type == ConditionType::AND)
			{
				result &= condition.condition();
			}
			else
			{
				result |= condition.condition();
			}

		}
		return result;
	}

	void DoEvent()
	{
		m_event();
	}

	// バリデーションチェック関数

	// 条件が一つもないときtrue
	bool IsNoCondition() const
	{
		return m_conditions.empty();
	}

	// イベントが設定されてないときtrue
	bool IsNoEvent() const
	{
		return !m_event;
	}

private:

	struct Condition
	{
		std::function<bool()> condition;
		ConditionType type;
	};

	// 条件
	// 複数可能
	std::list<Condition> m_conditions;
	// 条件を満たしたときの処理
	std::function<void()> m_event;
};