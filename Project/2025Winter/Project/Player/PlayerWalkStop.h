#pragma once
#include "MyLibrary/Utility/StateMachine.h"

class Player;

// •à‚«ˆÚ“®‚ð‚â‚ß‚½‚Æ‚«
class PlayerWalkStop : public StateNode<Player>
{
public:

	void OnEntry() override;
	void OnUpdate() override;
	void OnLeave() override;

private:

};

