#include "PlayerFall.h"

#include <MyLibrary/Core/Input.h>

#include "Player.h"
#include "PlayerAttackState.h"
#include "PlayerLanding.h"
#include "PlayerAirJump.h"
#include "PlayerAirDodge.h"

namespace
{
	const std::string kAnimName = "Armature|AirIdle";
	constexpr float kMoveSpeed = 1.0;
	const std::string kAttackName = "Air1";
}

void PlayerFall::OnEntry()
{
	m_parent.lock()->ChangeAnimation(kAnimName, true);
}

void PlayerFall::OnUpdate()
{
	if (m_parent.expired()) return;

	// ’…’n
	if (m_parent.lock()->IsGround())
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerLanding>());
		return;
	}

	// ‹ó’†UŒ‚
	if (m_parent.lock()->IsTrigger("Attack"))
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerAttackState>(kAttackName));
		return;
	}

	// ‹ó’†’·‰Ÿ‚µ
	if (m_parent.lock()->IsSkillAttack())
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerAttackState>());
		return;
	}

	// ‹ó’†ƒWƒƒƒ“ƒv
	if (m_parent.lock()->CanAirJump() && m_parent.lock()->IsTrigger("Jump"))
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerAirJump>());
		return;
	}

	// ‹ó’†‰ñ”ð
	if (m_parent.lock()->CanAirDodge() && m_parent.lock()->IsTrigger("Dodge"))
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerAirDodge>());
		return;
	}

	// ‚¿‚å‚Á‚ÆˆÚ“®‚Å‚«‚é
	m_parent.lock()->Move(kMoveSpeed);
}

void PlayerFall::OnLeave()
{
}
