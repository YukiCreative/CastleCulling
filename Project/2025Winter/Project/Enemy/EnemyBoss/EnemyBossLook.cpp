#include "EnemyBossLook.h"

#include "EnemyBoss.h"
#include "EnemyBossForward.h"
#include "EnemyBossCharge.h"
#include "EnemyBossArmSwing.h"
#include "EnemyBossJumpAttack.h"

#include "Project/Player/Player.h"

#include "MyLibrary/Sound/SoundManager.h"

namespace
{
	const std::string kRightAnimName = "Armature|RotateRight";
	const std::string kLeftAnimName = "Armature|RotateLeft";

	constexpr float kRotateSpeed = 0.1f;

	constexpr float kChargeTransitionThreshold = 1000000.0f;
	constexpr float kArmSwingAttackThreshold = 500.0f;

	const std::string kSound = "BossRoar1.mp3";
}

void EnemyBossLook::OnEntry()
{
	m_parent.lock()->ChangeAnimation(kRightAnimName, false);
	SoundManager::GetInstance().Play(kSound, 10000);
}

void EnemyBossLook::OnUpdate()
{
	if (m_parent.expired()) return;
	
	// プレイヤーの方へ向く
	m_parent.lock()->RotateToPlayer(kRotateSpeed);

	// アニメーションが終わったら何らかの状態へ遷移
	if (m_parent.lock()->IsAnimEnd())
	{
		// プレイヤーとの距離によってとる行動を変える
		Vector3 enemyToPlayer = m_parent.lock()->GetPlayer()->GetPos() - m_parent.lock()->GetPos();

		// 離れていたら突進
		if (enemyToPlayer.XZ().SqrMagnitude() > kChargeTransitionThreshold)
		{
			m_machine.lock()->ChangeState(std::make_shared<EnemyBossCharge>());
			return;
		}
		
		// 上方向にいたら腕を振り回す
		if (enemyToPlayer.y > kArmSwingAttackThreshold)
		{
			m_machine.lock()->ChangeState(std::make_shared<EnemyBossArmSwing>());
			return;
		}

		// 地面にいたらジャンプして地面を攻撃
		if (m_parent.lock()->GetPlayer()->IsGround())
		{
			m_machine.lock()->ChangeState(std::make_shared<EnemyBossJumpAttack>());
			return;
		}
	}
}

void EnemyBossLook::OnLeave()
{
}
