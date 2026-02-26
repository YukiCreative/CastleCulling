#include "GroundEliteIdle.h"

#include "GroundElite.h"

namespace
{
	const std::string kAnimName = "Armature|Idle";
}

void GroundEliteIdle::OnEntry()
{
	m_parent.lock()->ChangeAnimation(kAnimName, true);
}

void GroundEliteIdle::OnUpdate()
{
	// プレイヤーが一定距離離れたら接近


	// ランダム時間で攻撃遷移
}

void GroundEliteIdle::OnLeave()
{
}
