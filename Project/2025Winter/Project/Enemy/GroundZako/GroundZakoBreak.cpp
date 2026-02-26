#include "GroundZakoBreak.h"

#include "GroundZako.h"
#include "GroundZakoStun.h"

namespace
{
	const std::string kAnimName = "Armature|Break";

	constexpr float kStunTick = 300.0f;
}

void GroundZakoBreak::OnEntry()
{
	m_parent.lock()->ChangeAnimation(kAnimName, false);

	// ƒXƒ^ƒ“ŽžŠÔ‚ðÝ’è
	m_parent.lock()->StartStun(kStunTick);
}

void GroundZakoBreak::OnUpdate()
{
	if (m_parent.expired()) return;

	if (m_parent.lock()->IsAnimEnd())
	{
		m_machine.lock()->ChangeState(std::make_shared<GroundZakoStun>());
		return;
	}
}

void GroundZakoBreak::OnLeave()
{
}
