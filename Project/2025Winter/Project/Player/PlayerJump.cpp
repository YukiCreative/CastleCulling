#include "PlayerJump.h"
#include "Player.h"

#include "MyLibrary/Core/Input.h"

#include "PlayerAttackState.h"
#include "PlayerLanding.h"
#include "PlayerFall.h"
#include "PlayerAirJump.h"
#include "PlayerAirDodge.h"

namespace
{
	const std::string kAnimName = "Armature|StartJump";
	const Vector3 kJumpVel = {0.0f, 30.0f, 0.0f};
	constexpr float kMoveSpeed = 1.0f;

	const std::string kAttackName = "Air1";
	const std::string kHoldAttackName = "FallAttackStart";

	// ジャンプした瞬間は地面についているので、
	// ジャンプしてからこの時間まで着地判定を行わない
	constexpr float kLandingTick = 3.0;
}

void PlayerJump::OnEntry()
{
	// 着地イベント
	auto landingEvent = std::make_shared<StateEvent<Player>>();
	landingEvent->AddCondition([&]() {return m_parent.lock()->IsGround(); }, ConditionType::AND);
	landingEvent->AddCondition([&]() {return m_tick > kLandingTick; }, ConditionType::AND);
	landingEvent->SetEvent([&](){ m_machine.lock()->ChangeState(std::make_shared<PlayerLanding>()); });
	AddEvent(landingEvent);

	// アニメーション
	m_parent.lock()->ChangeAnimation(kAnimName, false);

	// ジャンプ
	m_parent.lock()->AddVel(kJumpVel);
}

void PlayerJump::OnUpdate()
{
	if (m_parent.expired()) return;

	// 空中攻撃
	if (m_parent.lock()->IsTrigger("Attack"))
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerAttackState>(kAttackName));
		return;
	}

	// 空中長押し
	if (m_parent.lock()->IsSkillAttack())
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerAttackState>());
		return;
	}

	// アニメーションが終わったらFallへ
	if (m_parent.lock()->IsAnimEnd())
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerFall>());
		return;
	}

	// 空中ジャンプ
	if (m_parent.lock()->CanAirJump() && m_parent.lock()->IsTrigger("Jump"))
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerAirJump>());
		return;
	}

	// 空中回避
	if (m_parent.lock()->CanAirDodge() && m_parent.lock()->IsTrigger("Dodge"))
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerAirDodge>());
		return;
	}
	
	// ちょっと移動できる
	m_parent.lock()->Move(kMoveSpeed);
}

void PlayerJump::OnLeave()
{
}
