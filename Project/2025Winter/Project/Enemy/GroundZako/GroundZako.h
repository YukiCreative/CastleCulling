#pragma once
#include "../Enemy.h"
#include "MyLibrary/Utility/StateMachine.h"
#include "MyLibrary/Utility/MyRandom.h"

class GroundZakoAttackCol;
class EffekseerEffect;

// ’nã‚É‚¢‚éG‹›“G
class GroundZako : public Enemy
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

	// UŒ‚”»’è‚ğ¶¬
	void GenerateAtatckCol();
	// UŒ‚”»’è‚ÌˆÊ’u‚ğ•Ô‚·
	const Vector3 GetAttackRigPos() const;
	// UŒ‚‚Ü‚Å‚Ì—P—\‚ğƒ‰ƒ“ƒ_ƒ€‚Éo‚·
	const float GetAttackInterval() const;

private:

	std::shared_ptr<StateMachine<GroundZako>> m_state;
	std::shared_ptr<GroundZakoAttackCol> m_attackCol;

	static std::normal_distribution<> s_attackDist;
};

