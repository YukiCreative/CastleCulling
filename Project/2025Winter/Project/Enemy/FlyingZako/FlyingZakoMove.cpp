#include "FlyingZakoMove.h"

#include "FlyingZako.h"
#include "FlyingZakoIdle.h"
#include "FlyingZakoDistanceThreshold.h"

#include "Project/Player/Player.h"

namespace
{
	const std::string kFowardAnimName = "Armature|Flap";
	constexpr float kMoveSpeed = 1.0f;
}

void FlyingZakoMove::OnEntry()
{
	m_parent.lock()->ChangeAnimation(kFowardAnimName, true);
}

void FlyingZakoMove::OnUpdate()
{
	if (m_parent.expired()) return;

	auto parent = m_parent.lock();
	auto player = parent->GetPlayer();

	// プレイヤーに向かって移動

	const Vector3 enemyToPlayer = player->GetPos().XZ() - parent->GetPos().XZ();

	parent->AddVel(enemyToPlayer.GetNormalize() * kMoveSpeed * TimeScale::GetInstance().GetTimeScale());

	// 回転
	parent->RotateToPlayer();

	// 高度維持
	parent->KeepHeight();

	// 一定距離内なら移動をやめる
	if (enemyToPlayer.SqrMagnitude() < FlyingZakoDistanceThreshold::kStopFowardThreshold)
	{
		m_machine.lock()->ChangeState(std::make_shared<FlyingZakoIdle>());
		return;
	}
}

void FlyingZakoMove::OnLeave()
{
}
