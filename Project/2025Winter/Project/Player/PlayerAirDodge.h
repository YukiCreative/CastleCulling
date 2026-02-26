#pragma once
#include "MyLibrary/Utility/StateMachine.h"

class Player;

// 空中でも回避したいよね？
// 空中ジャストはアニメーション変わらず
// エフェクトが光って無敵時間が延びる
class PlayerAirDodge : public StateNode<Player>
{
public:

	void OnEntry() override;
	void OnUpdate() override;
	void OnLeave() override;

private:

	bool m_isJustDodge = false;
	// スローモーション時間計測タイマー
	int m_slowTimer = 0;
};

