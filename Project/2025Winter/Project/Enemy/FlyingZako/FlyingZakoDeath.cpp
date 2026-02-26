#include "FlyingZakoDeath.h"

#include "FlyingZako.h"

namespace
{
	const std::string kStartAnimName = "Armature|DeathStart";
	const std::string kEndAnimName = "Armature|DeathEnd";
}

void FlyingZakoDeath::OnEntry()
{
	// 落下開始
	m_parent.lock()->ChangeAnimation(kStartAnimName, false);

	// 落ちるようにする
	m_parent.lock()->StartFall();
}

void FlyingZakoDeath::OnUpdate()
{
	if (m_parent.expired()) return;

	// 地面についたら着地モーションへ
	if (m_parent.lock()->IsGround() && m_parent.lock()->CheckAnimName(kStartAnimName))
	{
		m_parent.lock()->ChangeAnimation(kEndAnimName, false);
		return;
	}

	// 墜落モーションも終わったら消す
	if (m_parent.lock()->IsAnimEnd() && m_parent.lock()->CheckAnimName(kEndAnimName))
	{
		m_parent.lock()->Death();
		return;
	}
}

void FlyingZakoDeath::OnLeave()
{
}
