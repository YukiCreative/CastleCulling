#include "EnemyBossBreak.h"

#include "EnemyBoss.h"
#include "EnemyBossStun.h"

namespace
{
	const std::string kBreakAnimName = "Armature|Break";
}

void EnemyBossBreak::OnEntry()
{
	m_parent.lock()->ChangeAnimation(kBreakAnimName, false);
}

void EnemyBossBreak::OnUpdate()
{
	// アニメーションが終わったら
	if (m_parent.lock()->IsAnimEnd())
	{
		// スタン状態へ遷移
		m_machine.lock()->ChangeState(std::make_shared<EnemyBossStun>());
	}
}

void EnemyBossBreak::OnLeave()
{
}