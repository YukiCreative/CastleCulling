#pragma once
#include "MyLibrary/Utility/StateMachine.h"

class Player;

// ƒ_ƒbƒVƒ…ˆÚ“®‚ð‚â‚ß‚½‚Æ‚«
class PlayerDashStop : public StateNode<Player>
{
public:

	void OnEntry() override;
	void OnUpdate() override;
	void OnLeave() override;

private:

};

