#pragma once

#include "MyLibrary/Actor/AttackCol.h"

class EnemyBoss;

namespace DxLib
{
	struct tagMATRIX;
}

// 突進時の当たり判定
// 体全体を覆う
class EnemyBossChargeCol : public AttackCol, public std::enable_shared_from_this<EnemyBossChargeCol>
{
public:

	EnemyBossChargeCol();

	void Init(std::weak_ptr<EnemyBoss> parent);
	void Update() override;
	void Draw() const override;

	void CommitMove() override;

	void OnCollisionEnter(std::shared_ptr<Actor> actor) override;

	// ボスから呼ぶ
	void SetTransform(const Vector3& startPos,const Vector3& endPos);

	// 攻撃有効化
	void EnableAttack();
	// 攻撃無効化
	void DisableAttack();

private:

	std::weak_ptr<EnemyBoss> m_parent;

	// 攻撃判定として機能しているかどうか
	bool m_isAttacking = false;
};