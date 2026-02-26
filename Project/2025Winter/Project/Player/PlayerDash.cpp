#include "PlayerDash.h"
#include "Player.h"
#include "PlayerIdle.h"

#include "MyLibrary/Core/Input.h"
#include "PlayerJump.h"
#include "PlayerFall.h"
#include "PlayerAttackState.h"
#include "PlayerDodge.h"
#include "PlayerDashStop.h"
#include "PlayerWalk.h"

#include "MyLibrary/Sound/SoundManager.h"

namespace
{
	const std::string kAnimName = "Armature|Dash";
	const std::string kAttackName = "Ground1";
	constexpr float kMoveSpeed = 2.5f;
	constexpr float kStopGap = 0.1f;

	const std::string kSound = "Walk.wav";
}

void PlayerDash::OnEntry()
{
	if (m_parent.expired()) return;

	m_parent.lock()->ChangeAnimation(kAnimName, true);
}

void PlayerDash::OnUpdate()
{
	if (m_parent.expired()) return;

	Input& input = Input::GetInstance();

	m_beforeInputLength = m_inputLength;
	m_inputLength = input.GetLeftInputAxis().SqrMagnitude();

	m_soundTick += TimeScale::GetInstance().GetTimeScale();

	// ˆê’èŽžŠÔ‚²‚Æ‚É‘«‰¹‚ð–Â‚ç‚·
	// Œˆ‚ß‘Å‚¿
	if (m_soundTick > 16.0f)
	{
		SoundManager::GetInstance().Play(kSound, 10000);
		m_soundTick -= 16.0f;
	}

	if (m_parent.lock()->IsTrigger("Jump"))
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerJump>());
		return;
	}

	// ¡A‹ó’†‚É‚¢‚é‚È‚ç—Ž‚¿‚é
	if (m_parent.lock()->IsFall())
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerFall>());
		return;
	}

	// UŒ‚‚ª‰Ÿ‚³‚ê‚½‚ç
	if (m_parent.lock()->IsTrigger("Attack"))
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerAttackState>(kAttackName));
		return;
	}

	// ’·‰Ÿ‚µUŒ‚
	if (m_parent.lock()->IsSkillAttack())
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerAttackState>());
		return;
	}

	// ‰ñ”ð
	if (m_parent.lock()->IsTrigger("Dodge"))
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerDodge>());
		return;
	}

	// Ž~‚Ü‚Á‚½‚çStop
	if (!m_parent.lock()->IsMove())
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerDashStop>());
		return;
	}

	// •à‚«ó‘Ô‚É‚Í‘JˆÚ‚µ‚È‚¢

	// “ü—Í•ûŒü‚ÉˆÚ“®&‰ñ“]
	m_parent.lock()->Move(kMoveSpeed);
}

void PlayerDash::OnLeave()
{
}
