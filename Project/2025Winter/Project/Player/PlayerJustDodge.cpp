#include "PlayerJustDodge.h"

#include "MyLibrary/Time/TimeScale.h"
#include "MyLibrary/Core/Input.h"
#include "MyLibrary/Camera/CameraController.h"
#include "MyLibrary/Camera/Camera.h"

#include "PlayerIdle.h"
#include "Player.h"
#include "PlayerAttackState.h"

#include "MyLibrary/Sound/SoundManager.h"

namespace
{
	const std::string kAnimName = "Armature|JustDodge";

	constexpr float kInvincibleTick = 20.0f;

	constexpr float kDodgeForce = 10.0f;
	constexpr float kMoveTick = 10.0f;

	constexpr int kStartSlowFrame = 5;
	constexpr int kEndSlowFrame = 20;

	const std::string kSound = "JustDodge.mp3";
	const std::string kJustDodgeAttackSound = "Parry.mp3";
}

void PlayerJustDodge::OnEntry()
{
	// ƒAƒjƒ[ƒVƒ‡ƒ“
	m_parent.lock()->ChangeAnimation(kAnimName, false);

	// –³“GŽžŠÔ’Ç‰Á
	m_parent.lock()->SetInvincibleTick(kInvincibleTick);

	// ‰¹
	SoundManager::GetInstance().Play(kSound);
}

void PlayerJustDodge::OnUpdate()
{
	// Œü‚«‚ÉˆÚ“®
	if (m_tick < kMoveTick)
	{
		m_parent.lock()->AddVel(m_parent.lock()->GetDirXZ() * kDodgeForce * TimeScale::GetInstance().GetTimeScale());
	}

	// ˆê’èƒtƒŒ[ƒ€Œo‰ß‚Å“™”{‚É
	++m_frame;

	if (m_frame == kStartSlowFrame)
	{
		// ƒXƒ[ƒ‚[ƒVƒ‡ƒ“
		TimeScale::GetInstance().SetTimeScale(0.1f);
	}

	if (m_frame == kEndSlowFrame)
	{
		TimeScale::GetInstance().SetTimeScale(1.0f);
	}

	if (m_parent.lock()->IsAnimEnd())
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerIdle>());
		return;
	}

	// UŒ‚“ü—Í‚Å“ÁŽê‚ÈUŒ‚‚É”h¶‚µ‚½‚¢
	if (m_parent.lock()->IsTrigger("Attack"))
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerAttackState>("DodgeAttack"));
		// ƒJƒƒ‰U“®
		CameraController::GetInstance().GetCurrentCamera()->SetShake(30, 30);
		// Œø‰Ê‰¹
		SoundManager::GetInstance().Play(kJustDodgeAttackSound);
		return;
	}
}

void PlayerJustDodge::OnLeave()
{
}
