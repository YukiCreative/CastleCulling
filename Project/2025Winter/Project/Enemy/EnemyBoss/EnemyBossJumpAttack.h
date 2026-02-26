#pragma once

#include "MyLibrary/Utility/StateMachine.h"

class EnemyBoss;

// ƒWƒƒƒ“ƒv‚µ‚Ä’n–Ê‚ÉUŒ‚
class EnemyBossJumpAttack : public StateNode<EnemyBoss>
{
public:

	void OnEntry() override;
	void OnUpdate() override;
	void OnLeave() override;

private:

};