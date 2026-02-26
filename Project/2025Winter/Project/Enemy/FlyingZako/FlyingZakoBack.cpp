#include "FlyingZakoBack.h"

#include "FlyingZako.h"
#include "FlyingZakoIdle.h"
#include "FlyingZakoDistanceThreshold.h"

#include "Project/Player/Player.h"

namespace
{
	const std::string kAnimName = "Armature|BackFlap";
	constexpr float kMoveSpeed = 0.7f;
}

void FlyingZakoBack::OnEntry()
{
	m_parent.lock()->ChangeAnimation(kAnimName, true);
}

void FlyingZakoBack::OnUpdate()
{
	if (m_parent.expired()) return;

	auto parent = m_parent.lock();
	auto player = parent->GetPlayer();

	// プレイヤーから離れる方向に移動
	Vector3 playerToEnemy = parent->GetPos().XZ() - player->GetPos().XZ();

	parent->AddVel(playerToEnemy.GetNormalize() * kMoveSpeed * TimeScale::GetInstance().GetTimeScale());

	// 回転
	parent->RotateToPlayer();
	// 高度維持
	parent->KeepHeight();

	// 一定以上離れたらIdle
	if (playerToEnemy.SqrMagnitude() > FlyingZakoDistanceThreshold::kStopBackThreshold)
	{
		m_machine.lock()->ChangeState(std::make_shared<FlyingZakoIdle>());
		return;
	}
}

void FlyingZakoBack::OnLeave()
{
}
