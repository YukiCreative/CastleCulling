#include "GroundZakoDamage.h"
#include "GroundZako.h"
#include "GroundZakoIdle.h"

#include <string>

namespace
{
	const std::string kAnimName = "Armature|Damage";
	const std::string kAirAnimName = "Armature|AirDamage";
}

void GroundZakoDamage::OnEntry()
{
	m_parent.lock()->ChangeAnimation(kAnimName, false);
}

void GroundZakoDamage::OnUpdate()
{
	// アニメーションが終わったらIdleへ
	if (m_parent.lock()->IsAnimEnd())
	{
		m_machine.lock()->ChangeState(std::make_shared<GroundZakoIdle>());
		return;
	}
}

void GroundZakoDamage::OnLeave()
{
}
