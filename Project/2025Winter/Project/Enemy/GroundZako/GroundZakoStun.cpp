#include "GroundZakoStun.h"

#include "GroundZako.h"
#include "GroundZakoIdle.h"

namespace
{
	const std::string kAnimName = "Armature|BreakIdle";
}

void GroundZakoStun::OnEntry()
{
	m_parent.lock()->ChangeAnimation(kAnimName, true);
}

void GroundZakoStun::OnUpdate()
{
	if (m_parent.expired()) return;

	// ブレイクが終わるまで待機
	if (!m_parent.lock()->IsBreak())
	{
		m_machine.lock()->ChangeState(std::make_shared<GroundZakoIdle>());
		return;
	}
}
 
void GroundZakoStun::OnLeave()
{
}
