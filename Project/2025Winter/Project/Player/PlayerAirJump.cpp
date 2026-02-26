#include "PlayerAirJump.h"

#include "MyLibrary/Core/Input.h"
#include "MyLibrary/Physics/Rigid.h"

#include "Player.h"
#include "PlayerFall.h"
#include "PlayerLanding.h"
#include "PlayerAttackState.h"
#include "PlayerAirDodge.h"

namespace
{
	const std::string kAnimName = "Armature|FrontFlip";
	const Vector3 kJumpPower = {0.0f, 20.0f, 0.0f};
	constexpr float kMoveSpeed = 1.0f;

	const std::string kAttackName = "Air1";
	const std::string kHoldAttackName = "FallAttackStart";
}

void PlayerAirJump::OnEntry()
{
	m_parent.lock()->ChangeAnimation(kAnimName, false);

	// 自分にかかっている地面垂直方向の力をリセット
	m_parent.lock()->GetRigid().StopY();
	// 一度だけ力を加える
	m_parent.lock()->AddVel(kJumpPower);

	m_parent.lock()->AirJumped();
}

void PlayerAirJump::OnUpdate()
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
		m_machine.lock()->ChangeState(std::make_shared<PlayerAttackState>(kHoldAttackName));
		return;
	}

	// 最後までアニメーションが再生されれば落下へ
	if (m_parent.lock()->IsAnimEnd())
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerFall>());
		return;
	}

	// 途中で地面についたら着地モーション
	if (m_parent.lock()->IsGround())
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerLanding>());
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

void PlayerAirJump::OnLeave()
{
}
