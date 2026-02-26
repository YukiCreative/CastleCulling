#include "EnemyBossJumpAttack.h"

#include "EnemyBoss.h"
#include "EnemyBossLook.h"

#include "MyLibrary/Camera/CameraController.h"
#include "MyLibrary/Camera/Camera.h"
#include "MyLibrary/Sound/SoundManager.h"

namespace
{
	const std::string kAnimName = "Armature|JumpStump";

	constexpr float kAttackAreaPreviewTick = 60.0f;
	constexpr float kAttackTick = 116.0f;

	constexpr int kCameraShakeFrame = 20;
	constexpr int kCameraShakeStrength = 20;

	constexpr float kStartCautionEffectTick = 30.0f;

	const std::string kRoarSound = "BossRoar3.mp3";
	const std::string kAttackSound = "SpecialAttackEnd.mp3";
}

void EnemyBossJumpAttack::OnEntry()
{
	m_parent.lock()->ChangeAnimation(kAnimName, false);

	// UŒ‚—\’è”ÍˆÍo‚·
	auto attackAreaEvent = std::make_shared<StateEvent<EnemyBoss>>();
	attackAreaEvent->AddCondition([&]() {return m_tick > kAttackAreaPreviewTick; }, ConditionType::OR);
	attackAreaEvent->SetEvent([&]()
		{
			m_parent.lock()->GenerateGroundAttackRangePreview();
		});
	AddEvent(attackAreaEvent);

	// UŒ‚”»’è‚¾‚·
	auto attackEvent = std::make_shared<StateEvent<EnemyBoss>>();
	attackEvent->AddCondition([&]() {return m_tick > kAttackTick; }, ConditionType::OR);
	attackEvent->SetEvent([&]() 
		{
			m_parent.lock()->GenerateGroundAttackCol();
			// ‚Â‚¢‚Å‚É‰æ–ÊU“®
			CameraController::GetInstance().GetCurrentCamera()->SetShake(kCameraShakeFrame, kCameraShakeStrength);
			// ‰¹
			SoundManager::GetInstance().Play(kAttackSound, 10000);
		});
	AddEvent(attackEvent);

	auto effectEvent = std::make_shared<StateEvent<EnemyBoss>>();
	// ConditionType—v‚ç‚È‚¢‚æ‚Ë‚±‚ê
	// g‚Á‚Ä‚È‚¢‚à‚ñ
	effectEvent->AddCondition([&]() {return m_tick > kStartCautionEffectTick; }, ConditionType::OR);
	effectEvent->SetEvent([&]() { m_parent.lock()->GenerateCautionEffect(); });
	AddEvent(effectEvent);

	// º
	SoundManager::GetInstance().Play(kRoarSound, 10000);
}

void EnemyBossJumpAttack::OnUpdate()
{
	if (m_parent.expired()) return;

	// UŒ‚‚ªI‚í‚Á‚½‚çlook‚Ö
	if (m_parent.lock()->IsAnimEnd())
	{
		m_machine.lock()->ChangeState(std::make_shared<EnemyBossLook>());
		return;
	}
}

void EnemyBossJumpAttack::OnLeave()
{
}
