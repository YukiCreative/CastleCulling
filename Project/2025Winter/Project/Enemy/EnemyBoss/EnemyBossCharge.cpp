#include "EnemyBossCharge.h"

#include "EnemyBoss.h"

#include "EnemyBossLook.h"

#include "MyLibrary/Sound/SoundManager.h"

#include "Project/Player/Player.h"

namespace
{
	const std::string kChargeStartAnimName = "Armature|ChargePrepare";
	const std::string kChargeAnimName = "Armature|Charge";
	const std::string kChargeEndAnimName = "Armature|ChargeEnd";

	// 前進開始時間
	constexpr float kStartChargeTick = 40.0f;
	// 前進時間
	constexpr float kAddForceDuration = 80.0f;
	// 攻撃判定の持続時間
	constexpr float kAttackDuration = 80.0f;
	// 前進速度
	constexpr float kChargeSpeed = -5.0f;
	// 全体時間
	constexpr float kStateTick = 180.0f;

	const std::string kRoarSound = "BossRoar2.mp3";
	const std::string kFootSound = "BossCharge.mp3";
}

void EnemyBossCharge::OnEntry()
{
	m_parent.lock()->ChangeAnimation(kChargeStartAnimName, false);

	// 攻撃判定有効化
	auto attackEvent = std::make_shared<StateEvent<EnemyBoss>>();
	attackEvent->AddCondition([&]() {return m_tick > kStartChargeTick; }, ConditionType::OR);
	attackEvent->SetEvent([&]()
		{ 
			m_parent.lock()->EnableChargeCol();
			// アニメーションも変更
			m_parent.lock()->ChangeAnimation(kChargeAnimName, true);
			// 突進エフェクト
			m_parent.lock()->EnableChargeEffect();
		});
	AddEvent(attackEvent);

	// 攻撃判定無効化
	auto disableEvent = std::make_shared<StateEvent<EnemyBoss>>();
	disableEvent->AddCondition([&]() {return m_tick > kStartChargeTick + kAttackDuration; }, ConditionType::OR);
	disableEvent->SetEvent([&]()
		{
			m_parent.lock()->DisableChargeCol();
			// アニメーション変更
			m_parent.lock()->ChangeAnimation(kChargeEndAnimName, false);
			// 突進エフェクト削除
			m_parent.lock()->DisableChargeEffect();
		});
	AddEvent(disableEvent);

	// 突進終了
	auto endCharge = std::make_shared<StateEvent<EnemyBoss>>();
	endCharge->AddCondition([&]() { return m_parent.lock()->IsCollidePlayer(); }, ConditionType::OR);
	endCharge->SetEvent([&](){ m_tick = kStartChargeTick + kAddForceDuration; });
	AddEvent(endCharge);

	// 声
	SoundManager::GetInstance().Play(kRoarSound, 10000);
}

void EnemyBossCharge::OnUpdate()
{
	if (m_parent.expired()) return;

	// 前進
	if (m_tick > kStartChargeTick && m_tick < kStartChargeTick + kAddForceDuration)
	{
		m_parent.lock()->AddVel(m_parent.lock()->GetDirXZ() * kChargeSpeed * TimeScale::GetInstance().GetTimeScale());
	}

	m_soundTick += TimeScale::GetInstance().GetTimeScale();
	// 特定の時間足音を出す
	if (m_tick > 50.0f && m_tick < 130.0f && m_soundTick > 15.0f)
	{
		m_soundTick -= 15.0f;
		SoundManager::GetInstance().Play(kFootSound, 10000);
	}

	// アニメーションが終わったら遷移
	if (m_tick > kStateTick)
	{
		m_machine.lock()->ChangeState(std::make_shared<EnemyBossLook>());
		return;
	}
}

void EnemyBossCharge::OnLeave()
{
}
