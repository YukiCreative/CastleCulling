#pragma once

#include "MyLibrary/Utility/StateMachine.h"

class EnemyBoss;

// アニメーション流すだけ
class EnemyBossBreak : public StateNode<EnemyBoss>
{
public:

	void OnEntry() override;
	void OnUpdate() override;
	void OnLeave() override;

private:

};