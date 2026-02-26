#pragma once

#include "MyLibrary/Utility/StateMachine.h"

class Player;
class PostEffectVignette;

class PlayerDamage : public StateNode<Player>
{
public:

	void OnEntry() override;
	void OnUpdate() override;
	void OnLeave() override;

private:

	// ‰ñ”ğæs“ü—Í
	bool m_dodgeBuffer = false;

	std::shared_ptr<PostEffectVignette> m_vignette;

};

