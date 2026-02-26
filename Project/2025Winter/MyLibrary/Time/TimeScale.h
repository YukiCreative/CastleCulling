#pragma once
#include <algorithm>

// 係数を提供する
// スローモーションなどに使う
// 今のところゲーム全体にかかるので、個別にかけたいときは改造する
class TimeScale
{
private:
	TimeScale();
	TimeScale(const TimeScale&) = delete;
	void operator=(const TimeScale&) = delete;

	// 逆にはならない
	const float kMinTimeScale = 0.0f;

public:

	static TimeScale& GetInstance();

	// 1.0が等倍のゲームスピード
	float GetTimeScale() const { return m_timeScale; }
	// 優先度の値が今のTimeScaleを設定したときの優先度より小さければ適用されない
	void SetTimeScale(const float scale, const int priority = 0);
	// デフォルトの1.0に戻す
	// 優先度も0に戻る
	void ResetTimeScale();

private:

	// 1.0が等倍
	float m_timeScale = 1.0f;
	// 今の優先度
	int m_nowPriority = 0;
};

