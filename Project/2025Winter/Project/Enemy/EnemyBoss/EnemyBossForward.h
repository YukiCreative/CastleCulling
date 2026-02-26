#pragma once

#include "MyLibrary/Utility/StateMachine.h"

class EnemyBoss;

// ëOêi
class EnemyBossForward : public StateNode<EnemyBoss>
{
public:

	void OnEntry() override;
	void OnUpdate() override;
	void OnLeave() override;

private:

};