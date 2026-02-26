#pragma once

#include "MyLibrary/Utility/StateMachine.h"

class EnemyBoss;

// ìÀêi
class EnemyBossCharge : public StateNode<EnemyBoss>
{
public:

	void OnEntry() override;
	void OnUpdate() override;
	void OnLeave() override;

private:

	float m_soundTick = 0.0f;
	bool m_isCollidePlayer = false;
};