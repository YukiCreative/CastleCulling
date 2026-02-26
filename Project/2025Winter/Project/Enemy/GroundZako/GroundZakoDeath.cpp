#include "GroundZakoDeath.h"
#include "GroundZako.h"

namespace
{
	const std::string kAnimName = "Armature|DownBack";
}

void GroundZakoDeath::OnEntry()
{
	m_parent.lock()->ChangeAnimation(kAnimName, false);
}

void GroundZakoDeath::OnUpdate()
{
	if (m_parent.expired()) return;

	// アニメーションが終わったら消える
	if (m_parent.lock()->IsAnimEnd())
	{
		m_parent.lock()->Death();
		return;
	}
}

void GroundZakoDeath::OnLeave()
{
}
