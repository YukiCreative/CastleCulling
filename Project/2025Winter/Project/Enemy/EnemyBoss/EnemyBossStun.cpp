#include "EnemyBossStun.h"

#include "EnemyBoss.h"
#include "EnemyBossLook.h"

namespace
{
	const std::string kAnimName = "Armature|Stun";

	constexpr float kStunTick = 360.0f;
}

void EnemyBossStun::OnEntry()
{
	m_parent.lock()->ChangeAnimation(kAnimName, false);

	m_parent.lock()->StartStun(kStunTick);
}

void EnemyBossStun::OnUpdate()
{
	// 一定時間アニメーションして他の状態に移れない
	if (m_tick > kStunTick)
	{
		m_machine.lock()->ChangeState(std::make_shared<EnemyBossLook>());
		return;
	}
}

void EnemyBossStun::OnLeave()
{
}