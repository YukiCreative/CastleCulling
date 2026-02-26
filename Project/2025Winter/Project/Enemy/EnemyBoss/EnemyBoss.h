#pragma once
#include "../Enemy.h"
#include "MyLibrary/Utility/StateMachine.h"
#include "MyLibrary/Utility/MyRandom.h"

#include <array>

class EnemyBossHeadCol;
class EnemyBossArmCol;
class EnemyBossChargeCol;
class EffekseerEffect;
class BossUI;

// でかいボス
// DMC5のゴリアテみたいなのを想定
class EnemyBoss : public Enemy
{
public:

	void Init(const BattleObjectStatus& status) override;
	void Update() override;
	void Draw() const override;

	void CommitMove() override;

	void ChangeStateDamage() override;
	void ChangeStateDeath() override;
	void ChangeStateBreak() override;
	void ChangeStateIdle() override;
	void ChangeStateKnockUp() override;

	float GetColRadius() override;
	Vector3 GetHPUIPos() override;

	Vector3 GetLockOnOffset() override;

	// 腕有効化
	void EnableArmCol();
	// 腕無効化
	void DisableArmCol();
	// 突進有効化
	void EnableChargeCol();
	// 突進無効化
	void DisableChargeCol();
	// 攻撃判定の位置を返す
	const Vector3 GetAttackCautionRigPos() const;
	// 攻撃までの猶予をランダムに出す
	const float GetAttackInterval() const;
	// 地面攻撃の判定を出す
	void GenerateGroundAttackCol();

	// エフェクト生成
	void EnableChargeEffect();
	// エフェクト削除
	// すでにない場合は何もしない
	void DisableChargeEffect();
	// 地面の攻撃予測を出す
	void GenerateGroundAttackRangePreview();

private:

	std::shared_ptr<StateMachine<EnemyBoss>> m_state;

	static std::normal_distribution<> s_attackDist;

	// 腕の当たり判定
	std::array<std::shared_ptr<EnemyBossArmCol>, 2>  m_armCol;
	// 頭の当たり判定
	std::shared_ptr<EnemyBossHeadCol> m_headCol;
	// 突進の当たり判定
	std::shared_ptr<EnemyBossChargeCol> m_chargeCol;

	// 突進のエフェクト
	std::weak_ptr<EffekseerEffect> m_chargeEffect;

	// ボス用のUI
	std::shared_ptr<BossUI> m_bossUI;

private:

	void OnDead();
};

