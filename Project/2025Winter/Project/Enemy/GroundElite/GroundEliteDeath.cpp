#include "GroundEliteDeath.h"

#include "GroundElite.h"

namespace
{
	const std::string kAnimName = "Armature|Death";
}

void GroundEliteDeath::OnEntry()
{
	m_parent.lock()->ChangeAnimation(kAnimName, false);
}

void GroundEliteDeath::OnUpdate()
{
	if (m_parent.expired()) return;

	if (m_parent.lock()->IsAnimEnd())
	{
		m_parent.lock()->Death();
		return;
	}
}

void GroundEliteDeath::OnLeave()
{
}
