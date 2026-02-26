#pragma once
#include <algorithm>

// HP
struct HitPoint
{
public:
	void Init(const float _maxValue)
	{
		// 最大HPを設定し、現在HPもその値にする
		SetMaxValue(_maxValue);
		Refresh();
	}

	// 死んでるかを判定してくれます
	bool IsDead() const { return value <= 0.0f; }
	// 最大HPに回復
	void Refresh() { value = maxValue; }
	// 値を取得する
	float Value() const { return value; }

	// float型に変換できる
	operator float()
	{
		return value;
	}

	void operator+=(const float _value)
	{
		value += _value;
		value = std::min(value, maxValue);
	}

	// HPは0を下回ると死ぬ
	void operator-=(const float _value)
	{
		value -= _value;
		value = std::max(value, 0.0f);
	}

	// 最大値を変えたいときに使う
	// maxValueは0未満にならない 
	void SetMaxValue(const float _maxValue)
	{
		maxValue = _maxValue;
		maxValue = std::max(maxValue, 0.0f);
	}

	float GetRatio() const
	{
		return value / maxValue;
	}

private:

	float value = 0.0f;

	float maxValue = 0.0f;
};