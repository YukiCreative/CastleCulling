#include "FlyingZakoIdle.h"

#include "FlyingZako.h"
#include "FlyingZakoAttack.h"
#include "FlyingZakoMove.h"
#include "FlyingZakoBack.h"
#include "FlyingZakoDistanceThreshold.h"

#include "Project/Player/Player.h"

namespace
{
	const std::string kAnimName = "Armature|Flap";

	// この時間まで近づかれていたら逃げる
	constexpr float kBackTickLength = 180.0f;
}

void FlyingZakoIdle::OnEntry()
{
	m_parent.lock()->ChangeAnimation(kAnimName, true);
	m_attackInterval = m_parent.lock()->GetAttackInterval();
}

void FlyingZakoIdle::OnUpdate()
{
	if (m_parent.expired()) return;

	auto parent = m_parent.lock();

	// プレイヤーのほうを向く
	parent->RotateToPlayer();
	// 高度維持
	parent->KeepHeight();

	// ランダム時間経過したら攻撃
	if (m_tick > m_attackInterval)
	{
		m_machine.lock()->ChangeState(std::make_shared<FlyingZakoAttack>());
		return;
	}

	// プレイヤーと一定距離離れたら近づく
	if ((m_parent.lock()->GetPlayer()->GetPos().XZ() - m_parent.lock()->GetPos().XZ()).SqrMagnitude() > FlyingZakoDistanceThreshold::kFowardThreshold)
	{
		m_machine.lock()->ChangeState(std::make_shared<FlyingZakoMove>());
		return;
	}

	// プレイヤーと一定距離近づいたら離れる
	if ((m_parent.lock()->GetPlayer()->GetPos().XZ() - m_parent.lock()->GetPos().XZ()).SqrMagnitude() < FlyingZakoDistanceThreshold::kBackThreshold)
	{
		// すぐに離れられると攻撃が当たらなくてムカつくので一定時間猶予を持たせる
		m_backTick += TimeScale::GetInstance().GetTimeScale();
		if (m_backTick > kBackTickLength)
		{
			m_machine.lock()->ChangeState(std::make_shared<FlyingZakoBack>());
			return;
		}
	}
	else
	{
		// そうでないときは元に戻しとく
		m_backTick = 0.0f;
	}
}

void FlyingZakoIdle::OnLeave()
{

}
