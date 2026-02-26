#pragma once

#include "MyLibrary/Utility/StateMachine.h"

class EnemyBoss;

// “Ëi
class EnemyBossDeath : public StateNode<EnemyBoss>
{
public:

	void OnEntry() override;
	void OnUpdate() override;
	void OnLeave() override;

private:

};