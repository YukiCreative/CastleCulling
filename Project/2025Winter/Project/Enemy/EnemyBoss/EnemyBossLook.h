#pragma once

#include "MyLibrary/Utility/StateMachine.h"

class EnemyBoss;

// 待機状態を作ろうとしたが、そもそも大半のゲームの敵に待機状態などないのでは？と思った
// この状態は攻撃の合間にプレイヤーに向くだけになった
class EnemyBossLook : public StateNode<EnemyBoss>
{
public:

	void OnEntry() override;
	void OnUpdate() override;
	void OnLeave() override;

private:

};