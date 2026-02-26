#include "PlayerDashStop.h"

#include "Player.h"
#include "PlayerIdle.h"
#include "PlayerDash.h"
#include "PlayerWalk.h"
#include "PlayerAttackState.h"
#include "PlayerJump.h"
#include "PlayerDodge.h"

#include "MyLibrary/Core/Input.h"

#include <string>

namespace
{
	const std::string kAnimName = "Armature|DashStop";
	const std::string kAttackName = "Ground1";
}

void PlayerDashStop::OnEntry()
{
	m_parent.lock()->ChangeAnimation(kAnimName, false);
}

void PlayerDashStop::OnUpdate()
{
	if (m_parent.expired()) return;

	auto player = m_parent.lock();
	auto& input = Input::GetInstance();

	if (player->IsAnimEnd())
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerIdle>());
		return;
	}

	if (player->IsRun())
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerDash>());
		return;
	}

	if (player->IsMove())
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerWalk>());
		return;
	}

	if (m_parent.lock()->IsTrigger("Attack"))
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerAttackState>(kAttackName));
		return;
	}

	// ’·‰Ÿ‚µUŒ‚
	if (player->IsSkillAttack())
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerAttackState>());
		return;
	}

	if (m_parent.lock()->IsTrigger("Jump"))
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerJump>());
		return;
	}

	// ‰ñ”ð
	if (m_parent.lock()->IsTrigger("Dodge"))
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerDodge>());
		return;
	}
}

void PlayerDashStop::OnLeave()
{
}
