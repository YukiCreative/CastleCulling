#pragma once

#include "MyLibrary/Utility/StateMachine.h"

class Player;

class PlayerJustDodge : public StateNode<Player>
{
public:

	void OnEntry() override;
	void OnUpdate() override;
	void OnLeave() override;

private:

	// スローモーションの制御
	int m_frame = 0;
};

