#include "FlyingZakoBreak.h"

#include "FlyingZako.h"
#include "FlyingZakoStun.h"

namespace
{
	const std::string kBreakAnimName = "Armature|Break";
	const std::string kFallStartAnimName = "Armature|DownStart";
	const std::string kFallEndAnimName = "Armature|DownEnd";

	constexpr float kStunTick = 300.0f;
}

void FlyingZakoBreak::OnEntry()
{
	m_parent.lock()->ChangeAnimation(kBreakAnimName, false);

	m_parent.lock()->StartStun(kStunTick);

	m_parent.lock()->StartFall();
}

void FlyingZakoBreak::OnUpdate()
{
	if (m_parent.expired()) return;

	// Berakアニメーションが終わったら落ちるアニメーション
	if (m_parent.lock()->IsAnimEnd() && m_parent.lock()->CheckAnimName(kBreakAnimName))
	{
		m_parent.lock()->ChangeAnimation(kFallStartAnimName, false);
		return;
	}

	// 地面についたら激突アニメーション
	if (m_parent.lock()->IsGround() && m_parent.lock()->CheckAnimName(kFallStartAnimName))
	{
		m_parent.lock()->ChangeAnimation(kFallEndAnimName, false);
		m_parent.lock()->EndFall();
		return;
	}

	// 激突アニメーションが終わったらスタン状態へ
	if (m_parent.lock()->IsAnimEnd() && m_parent.lock()->CheckAnimName(kFallEndAnimName))
	{
		m_machine.lock()->ChangeState(std::make_shared<FlyingZakoStun>());
		return;
	}
}

void FlyingZakoBreak::OnLeave()
{
}
