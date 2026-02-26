#pragma once

#include "MyLibrary/Utility/StateMachine.h"

class EnemyBoss;

// ‘åƒ_ƒEƒ“
class EnemyBossStun : public StateNode<EnemyBoss>
{
public:

	void OnEntry() override;
	void OnUpdate() override;
	void OnLeave() override;

private:

};