#include "FlyingZakoGetUp.h"

#include "FlyingZako.h"
#include "FlyingZakoIdle.h"

namespace
{
	const std::string kAnimName = "Armature|GetUp";
	constexpr float kUpSpeed = 0.5f;
}

void FlyingZakoGetUp::OnEntry()
{
	m_parent.lock()->ChangeAnimation(kAnimName, false);
}

void FlyingZakoGetUp::OnUpdate()
{
	if (m_parent.expired()) return;

	if (m_parent.lock()->IsAnimEnd())
	{
		m_machine.lock()->ChangeState(std::make_shared<FlyingZakoIdle>());
		return;
	}

	// 一定のタイミングから浮上
	if (m_tick > 60.0f)
	{
		m_parent.lock()->KeepHeight();
	}
}

void FlyingZakoGetUp::OnLeave()
{
}
