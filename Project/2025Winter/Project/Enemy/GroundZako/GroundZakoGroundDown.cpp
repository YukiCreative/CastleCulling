#include "GroundZakoGroundDown.h"

#include "GroundZako.h"
#include "GroundZakoIdle.h"

namespace
{
	const std::string kAnimName = "Armature|GroundClash";
}

void GroundZakoGroundDown::OnEntry()
{
	m_parent.lock()->ChangeAnimation(kAnimName, false);
	m_parent.lock()->SetUndaunted(true);
}

void GroundZakoGroundDown::OnUpdate()
{
	if (m_parent.expired()) return;
	
	if (m_parent.lock()->IsAnimEnd())
	{
		m_machine.lock()->ChangeState(std::make_shared<GroundZakoIdle>());
		return;
	}
}

void GroundZakoGroundDown::OnLeave()
{
	m_parent.lock()->SetUndaunted(false);
}
