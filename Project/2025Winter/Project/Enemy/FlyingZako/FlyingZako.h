#pragma once
#include "Project/Enemy/Enemy.h"
#include "MyLibrary/Utility/StateMachine.h"
#include <random>

class FlyingZakoAttackCol;
class Sound;

namespace DxLib
{
	struct tagMATRIX;
}

class FlyingZako : public Enemy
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

	// 攻撃判定を生成
	void GenerateAtatckCol();
	// 攻撃判定の位置を返す
	const Vector3 GetAttackRigPos() const;
	// 行列返します
	DxLib::tagMATRIX GetAttackRigMat() const;
	// ブレスの口の方向の単位ベクトルを返します
	const Vector3 GetAttakDir() const;
	// 攻撃までの猶予をランダムに出す
	const float GetAttackInterval() const;
	// 落下する
	void StartFall() const;
	// 落下終了
	void EndFall() const;

	// プレイヤーの方を向く
	// 速度は一定
	void RotateToPlayer();
	// 高度を直下の地面ポリゴンから一定に保つ
	void KeepHeight();

	// 攻撃状態か
	bool IsAttacking() const { return m_isAttacking; }
	void SetAttackState(const bool attackingOrNot) { m_isAttacking = attackingOrNot; }

private:

	std::shared_ptr<StateMachine<FlyingZako>> m_state;
	std::shared_ptr<FlyingZakoAttackCol> m_attackCol;

	static std::normal_distribution<> s_attackDist;

	std::weak_ptr<Sound> m_flySound;

	// 攻撃中…
	bool m_isAttacking = false;
};

