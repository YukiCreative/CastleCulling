#include "FlyingZakoAttack.h"

#include "FlyingZako.h"
#include "FlyingZakoIdle.h"

#include "MyLibrary/Sound/SoundManager.h"

namespace
{
	const std::string kAnimName = "Armature|BreathAttack";
	const std::string kAttackSound = "WyvernBress.mp3";
}

void FlyingZakoAttack::OnEntry()
{
	m_parent.lock()->ChangeAnimation(kAnimName, false);

	// 特定のタイミングで攻撃判定を出す
	auto enableAttackCol = std::make_shared<StateEvent<FlyingZako>>();
	enableAttackCol->AddCondition([&]() {return m_tick > 30.0f; }, ConditionType::OR);
	enableAttackCol->SetEvent([&]() { m_parent.lock()->GenerateAtatckCol(); });
	AddEvent(enableAttackCol);

	// 攻撃中です
	m_parent.lock()->SetAttackState(true);

	// 音出す
	SoundManager::GetInstance().Play(kAttackSound);
}

void FlyingZakoAttack::OnUpdate()
{
	if (m_parent.expired()) return;

	if (m_parent.lock()->IsAnimEnd())
	{
		m_machine.lock()->ChangeState(std::make_shared<FlyingZakoIdle>());
		return;
	}
}

void FlyingZakoAttack::OnLeave()
{
	m_parent.lock()->SetAttackState(false);
}
