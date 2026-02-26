#pragma once
#include "MyLibrary/Utility/StateMachine.h"

class Player;

class PlayerLanding : public StateNode<Player>
{
public:

	void OnEntry() override;
	void OnUpdate() override;
	void OnLeave() override;

private:

	// ƒWƒƒƒ“ƒv‚Ì“ü—Í‚ðŽæ“¾‚µ‚½‚©
	bool m_isBufferJump = false;
	bool m_isBufferDodge = false;
};

