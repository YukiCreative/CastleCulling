#include "EnemyBossDeath.h"

#include "EnemyBoss.h"

#include "EnemyBossLook.h"

// Attack1とコードがほぼ同じなのですが

namespace
{
	const std::string kAnimName = "Armature|Death";
}

void EnemyBossDeath::OnEntry()
{
	m_parent.lock()->ChangeAnimation(kAnimName, false);
}

void EnemyBossDeath::OnUpdate()
{
	if (m_parent.expired()) return;

	// アニメーションが終わったら消える
	if (m_parent.lock()->IsAnimEnd())
	{
		m_parent.lock()->Death();
		return;
	}
}

void EnemyBossDeath::OnLeave()
{
}
