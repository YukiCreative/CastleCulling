#pragma once
#include "MyLibrary/Utility/StateMachine.h"

class Player;

// ˆÚ“®‚ð‚â‚ß‚½‚Æ‚«
class PlayerWalk : public StateNode<Player>
{
public:

	void OnEntry() override;
	void OnUpdate() override;
	void OnLeave() override;


private:

	float m_soundTick = 0.0f;

};

