#include "FlyingZakoDamage.h"

#include "FlyingZako.h"
#include "FlyingZakoIdle.h"

namespace
{
	const std::string kAnimName = "Armature|Damage";
}

void FlyingZakoDamage::OnEntry()
{
	m_parent.lock()->ChangeAnimation(kAnimName, false);
}

void FlyingZakoDamage::OnUpdate()
{
	if (m_parent.expired()) return;

	if (m_parent.lock()->IsAnimEnd())
	{
		m_machine.lock()->ChangeState(std::make_shared<FlyingZakoIdle>());
		return;
	}
}

void FlyingZakoDamage::OnLeave()
{
}
