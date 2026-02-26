#pragma once
#include "MyLibrary/Actor/AttackCol.h"

// 敵の攻撃
// デバッグ用
class EnemyAttackCol : public AttackCol
{
public:

	void Init();
	void Update() override;
	void Draw() const override;

	void CommitMove() override; 

private:



};

