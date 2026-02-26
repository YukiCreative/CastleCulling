#include "PlayerIdle.h"
#include "Player.h"
#include "PlayerDash.h"

#include "MyLibrary/Core/Input.h"

#include "PlayerAttackState.h"
#include "PlayerJump.h"
#include "PlayerFall.h"
#include "PlayerDodge.h"
#include "PlayerWalk.h"

namespace
{
	const std::string kAnimName = "Armature|Idle";
	const std::string kAttackName = "Ground1";
}

void PlayerIdle::OnEntry()
{
	if (m_parent.expired()) return;

	// アニメーション
	m_parent.lock()->ChangeAnimation(kAnimName, true);
}

void PlayerIdle::OnUpdate()
{
	if (m_parent.expired()) return;

	auto player = m_parent.lock();

	// 今、空中にいるなら落ちる
	if (m_parent.lock()->IsFall())
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerFall>());
		return;
	}

	// ジャンプ
	if (m_parent.lock()->IsTrigger("Jump"))
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerJump>());
		return;
	}

	// 回避
	if (m_parent.lock()->IsTrigger("Dodge"))
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerDodge>());
		return;
	}

	// 移動
	if (player->IsRun())
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerDash>());
		return;
	}

	// 歩き
	if (player->IsMove())
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerWalk>());
		return;
	}

	// 長押し攻撃
	if (player->IsSkillAttack())
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerAttackState>());
		return;
	}

	// 通常攻撃
	if (m_parent.lock()->IsTrigger("Attack"))
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerAttackState>("Ground1"));
		return;
	}
}

void PlayerIdle::OnLeave()
{
}
