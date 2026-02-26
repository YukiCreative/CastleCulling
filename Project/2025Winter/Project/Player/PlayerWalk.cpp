#include "PlayerWalk.h"

#include "Player.h"
#include "PlayerWalkStop.h"
#include "PlayerDash.h"
#include "PlayerAttackState.h"
#include "PlayerDodge.h"
#include "PlayerFall.h"
#include "PlayerJump.h"

#include "MyLibrary/Core/Input.h"
#include "MyLibrary/Sound/SoundManager.h"

#include <string>

namespace
{
	const std::string kAnimName = "Armature|Walk";
	const std::string kAttackName = "Ground1";

	constexpr float kMoveSpeed = 1.3f;

	const std::string kSound = "Walk.wav";
}

void PlayerWalk::OnEntry()
{
	m_parent.lock()->ChangeAnimation(kAnimName, true);
}

void PlayerWalk::OnUpdate()
{
	if (m_parent.expired()) return;

	auto player = m_parent.lock();
	auto& input = Input::GetInstance();

	m_soundTick += TimeScale::GetInstance().GetTimeScale();

	// 一定時間ごとに足音を鳴らす
	// 決め打ち
	if (m_soundTick > 32.0f)
	{
		SoundManager::GetInstance().Play(kSound, 10000);
		m_soundTick -= 32.0f;
	}

	if (!player->IsMove())
	{
		// ストップアニメーション
		m_machine.lock()->ChangeState(std::make_shared<PlayerWalkStop>());
		return;
	}

	if (player->IsRun())
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerDash>());
		return;
	}

	// 回避
	if (m_parent.lock()->IsTrigger("Dodge"))
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerDodge>());
		return;
	}

	if (m_parent.lock()->IsTrigger("Attack"))
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerAttackState>(kAttackName));
		return;
	}

	if (player->IsSkillAttack())
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerAttackState>());
		return;
	}

	// 今、空中にいるなら落ちる
	if (player->IsFall())
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerFall>());
		return;
	}

	if (m_parent.lock()->IsTrigger("Jump"))
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerJump>());
		return;
	}

	player->Move(kMoveSpeed);
}

void PlayerWalk::OnLeave()
{
}
