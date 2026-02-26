#include "GroundZakoAttack.h"

#include "GroundZako.h"
#include "GroundZakoIdle.h"

namespace
{
	const std::string kAninName = "Armature|Bite";

	constexpr float kStartCautionEffectTick = 20.0f;

	// UŒ‚”­¶Tick
	constexpr float kEnableAttackTick = 50.0f;

	// UŒ‚‘O‚ÌˆÚ“®
	constexpr float kAttackChargeTick = 45.0f;
	constexpr float kAddForceDuration = 10.0f;

	constexpr float kAttackBackTick = 20.0f;
	constexpr float kAttackBackDuration = 5.0f;

	constexpr float kForce = 10.0f;
	constexpr float kBackForce = 3.0f;
}

void GroundZakoAttack::OnEntry()
{
	m_parent.lock()->ChangeAnimation(kAninName, false);

	// ‹v‚µ‚Ô‚è‚ÌƒCƒxƒ“ƒg
	auto attackColEvent = std::make_shared<StateEvent<GroundZako>>();
	attackColEvent->AddCondition([&]() {return m_tick > kEnableAttackTick; }, ConditionType::OR);
	attackColEvent->SetEvent([&]() { m_parent.lock()->GenerateAtatckCol(); });
	AddEvent(attackColEvent);

	auto effectEvent = std::make_shared<StateEvent<GroundZako>>();
	// ConditionType—v‚ç‚È‚¢‚æ‚Ë‚±‚ê
	// Žg‚Á‚Ä‚È‚¢‚à‚ñ
	effectEvent->AddCondition([&]() {return m_tick > kStartCautionEffectTick; }, ConditionType::OR);
	effectEvent->SetEvent([&]() { m_parent.lock()->GenerateCautionEffect(); });
	AddEvent(effectEvent);
}

void GroundZakoAttack::OnUpdate()
{
	if (m_parent.expired()) return;

	// UŒ‚‚Ì‘O‚É‚¿‚å‚Á‚ÆŒã‘Þ‚·‚é
	if (m_tick > kAttackBackTick && m_tick < kAttackBackTick + kAttackBackDuration)
	{
		// —Í‰Á‚¦‚é
		m_parent.lock()->AddVel(-m_parent.lock()->GetDirXZ() * kBackForce * TimeScale::GetInstance().GetTimeScale());
	}

	// UŒ‚‚ÌuŠÔAƒvƒŒƒCƒ„[‚ÉÚ‹ß‚·‚é
	if (m_tick > kAttackChargeTick && m_tick < kAttackChargeTick + kAddForceDuration)
	{
		// —Í‰Á‚¦‚é
		m_parent.lock()->AddVel(m_parent.lock()->GetDirXZ() * kForce * TimeScale::GetInstance().GetTimeScale());
	}

	if (m_parent.lock()->IsAnimEnd())
	{
		m_machine.lock()->ChangeState(std::make_shared<GroundZakoIdle>());
		return;
	}
}

void GroundZakoAttack::OnLeave()
{
}
