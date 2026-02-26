#pragma once
#include "MyLibrary/Utility/StateMachine.h"

class Player;

class PlayerIdle : public StateNode<Player>
{
public:

	void OnEntry () override;
	void OnUpdate() override;
	void OnLeave () override;


private:

};

