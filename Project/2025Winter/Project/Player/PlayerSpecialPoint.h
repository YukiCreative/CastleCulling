#pragma once

#include "MyLibrary/Utility/RangeLimitedValue.h"

// プレイヤーの必殺技ゲージの管理を分けただけ
// それぞれの攻撃判定などがプレイヤーからアクセスする
class PlayerSpecialPoint
{
public:

	// 今最大量の何割か
	// 0～1で返ってきます
	float GetRatio() const;
	// 最大か
	bool IsMax() const;

	// 追加
	// マイナスを代入すれば減らせます
	void AddSP(const float amount);

	// 時間による減衰などを行います
	void UpdateSpecialPoint();

	// ゲージをゼロにします
	void Clear();

private:

	RangeLimitedValue<float, 0.0f, 1.0f> m_specialPoint;

};

