#pragma once
#include "MyLibrary/Utility/StateMachine.h"

class Player;

class PlayerDash : public StateNode<Player>
{
public:

	void OnEntry() override;
	void OnUpdate() override;
	void OnLeave() override;

private:

	// スティックの入力速度を計測するために使う
	float m_inputLength = 0.0f;
	float m_beforeInputLength = 0.0f;
	float m_soundTick = 0.0f;
};

