#pragma once
#include "MyLibrary/Utility/StateMachine.h"

class Player;

class PlayerDodge : public StateNode<Player>
{
public:
	// 連続入力回数
	PlayerDodge(const int num = 1);

	void OnEntry() override;
	void OnUpdate() override;
	void OnLeave() override;

private:

	// 連続回避先行入力フラグ
	bool m_isTypeAheadDodge = false;
	bool m_isTypeAheadAttack = false;

	int m_continueNum = 0;
};

