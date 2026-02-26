#pragma once
#include "MyLibrary/Actor/Actor.h"

// プレイヤーのジャスト回避判定
class PlayerDodgeCol : public Actor
{
public:
	PlayerDodgeCol();

	void Init();
	void Update() override;
	void Draw() const override;

	void OnCollisionEnter(std::shared_ptr<Actor> actor) override;
	void OnCollisionStay(std::shared_ptr<Actor> actor) override;

	void CommitMove() override;

	bool IsHitEnemy() const { return m_isHitEnemyAttackInThisFrame; }

	// Playerがヒット確認をした後にリセットする
	void ResetHitFlag() { m_isHitEnemyAttackInThisFrame = false; }

private:

	bool m_isHitEnemyAttackInThisFrame = false;

};

