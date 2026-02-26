#include "EnemyBossArmSwing.h"

#include "EnemyBoss.h"

#include "EnemyBossLook.h"

namespace
{
	const std::string kAnimName = "Armature|ArmBunbun";

	constexpr float kEnableAttackTick = 140.0f;
	constexpr float kAttackDuration = 180.0f;
}

void EnemyBossArmSwing::OnEntry()
{
	m_parent.lock()->ChangeAnimation(kAnimName, false);

	// 攻撃判定
	auto enableAttack = std::make_shared<StateEvent<EnemyBoss>>();
	enableAttack->AddCondition([&]() {return m_tick > kEnableAttackTick; }, ConditionType::OR);
	enableAttack->SetEvent([&]() {m_parent.lock()->EnableArmCol(); });
	AddEvent(enableAttack);

	auto disableAttack = std::make_shared<StateEvent<EnemyBoss>>();
	disableAttack->AddCondition([&]() {return m_tick > kEnableAttackTick + kAttackDuration; }, ConditionType::OR);
	disableAttack->SetEvent([&]() {m_parent.lock()->DisableArmCol(); });
	AddEvent(disableAttack);
}

void EnemyBossArmSwing::OnUpdate()
{
	if (m_parent.expired()) return;

	// アニメーションが終わったらLookに戻る
	if (m_parent.lock()->IsAnimEnd())
	{
		m_machine.lock()->ChangeState(std::make_shared<EnemyBossLook>());
		return;
	}
}

void EnemyBossArmSwing::OnLeave()
{
}
