#pragma once

#include "MyLibrary/Actor/AttackCol.h"

class EnemyBoss;
class EffekseerEffect;

namespace DxLib
{
	struct tagMATRIX;
}

// 地面の攻撃の当たり判定
// 当たり判定をいちいちクラス化せずに生成する仕組みが欲しくなってきた
class EnemyBossGroundAttackCol : public AttackCol, public std::enable_shared_from_this<EnemyBossGroundAttackCol>
{
public:

	void Init(std::weak_ptr<EnemyBoss> parent);
	void Update() override;
	void Draw() const override;

	void CommitMove() override;

	void OnCollisionEnter(std::shared_ptr<Actor> actor) override;

	// 攻撃有効化
	void EnableAttack();
	// 攻撃無効化
	void DisableAttack();

private:

	std::weak_ptr<EnemyBoss> m_parent;

	std::weak_ptr<EffekseerEffect> m_effect;

	// 攻撃判定として機能しているかどうか
	bool m_isAttacking = false;

	// 寿命測るタイマー
	float m_time = 0.0f;
};