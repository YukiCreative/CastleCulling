#include "PlayerWalkStop.h"

#include "Player.h"
#include "PlayerIdle.h"
#include "PlayerDash.h"
#include "PlayerAttackState.h"
#include "PlayerJump.h"
#include "PlayerDodge.h"

#include "MyLibrary/Core/Input.h"

#include <string>


namespace
{
	const std::string kAnimName = "Armature|WalkStop";
	const std::string kAttackName = "Ground1";
}

void PlayerWalkStop::OnEntry()
{
	m_parent.lock()->ChangeAnimation(kAnimName, false);
}

void PlayerWalkStop::OnUpdate()
{
	if (m_parent.expired()) return;

	auto& input = Input::GetInstance();

	std::shared_ptr<Player> player = m_parent.lock();

	// アニメーションが終わったら待機
	if (player->IsAnimEnd())
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerIdle>());
		return;
	}

	// 移動するなら遷移
	if (player->IsMove())
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerDash>());
		return;
	}

	if (m_parent.lock()->IsTrigger("Attack"))
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerAttackState>(kAttackName));
		return;
	}

	// 長押し
	if (player->IsSkillAttack())
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerAttackState>());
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
}

void PlayerWalkStop::OnLeave()
{
}
