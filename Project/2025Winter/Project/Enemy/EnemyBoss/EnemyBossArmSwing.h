#pragma once

#include "MyLibrary/Utility/StateMachine.h"

class EnemyBoss;

// ˜rƒuƒ“ƒuƒ“
class EnemyBossArmSwing : public StateNode<EnemyBoss>
{
public:

	void OnEntry() override;
	void OnUpdate() override;
	void OnLeave() override;

private:

};