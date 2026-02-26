#pragma once

#include "MyLibrary/Actor/AttackCol.h"

class EnemyBoss;

namespace DxLib
{
	struct tagMATRIX;
}

// 腕の当たり判定
// 押し戻し判定がある
class EnemyBossArmCol : public AttackCol, public std::enable_shared_from_this<EnemyBossArmCol>
{
public:

	EnemyBossArmCol();

	void Init(std::weak_ptr<EnemyBoss> parent);
	void Update() override;
	void Draw() const override;

	void CommitMove() override;

	void OnCollisionEnter(std::shared_ptr<Actor> actor) override;

	// ボスから呼ぶ
	// 自身の向きと位置を設定
	void SetTransform(DxLib::tagMATRIX& mat);

	// 攻撃有効化
	void EnableAttack();
	// 攻撃無効化
	void DisableAttack();

private:

	std::weak_ptr<EnemyBoss> m_parent;

	// 攻撃判定として機能しているかどうか
	bool m_isAttacking = false;
};