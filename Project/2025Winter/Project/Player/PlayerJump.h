#pragma once
#include "MyLibrary/Utility/StateMachine.h"

class Player;

class PlayerJump : public StateNode<Player>
{
public:

	void OnEntry() override;
	void OnUpdate() override;
	void OnLeave() override;
		
private:
};

