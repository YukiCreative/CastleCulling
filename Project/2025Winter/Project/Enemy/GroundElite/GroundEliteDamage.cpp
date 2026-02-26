#include "GroundEliteDamage.h"

#include "GroundElite.h"
#include "GroundEliteIdle.h"

namespace
{
	const std::string kAnimName = "Armature|HitFront";
}

void GroundEliteDamage::OnEntry()
{
	m_parent.lock()->ChangeAnimation(kAnimName, false);
}

void GroundEliteDamage::OnUpdate()
{
	// 書いてることどの敵のどの状態でも一緒だな
	if (m_parent.expired()) return;

	// アニメーション終わったらIdle
	if (m_parent.lock()->IsAnimEnd())
	{
		m_machine.lock()->ChangeState(std::make_shared<GroundEliteIdle>());
		return;
	}
}

void GroundEliteDamage::OnLeave()
{
}
