#pragma once

#include "MyLibrary/Utility/StateMachine.h"

class Player;
struct PlayerAttackData;

// 必殺技の攻撃状態
// 剣の当たり判定を使わないのでPlayerAttackStateとは違う
class PlayerSpecialAttack : public StateNode<Player>
{
public:

	void OnEntry() override;
	void OnUpdate() override;
	void OnLeave() override;

private:

	// 外部から読み込めるように
	std::shared_ptr<PlayerAttackData> m_attackData;

private:

	// 攻撃判定出したりするイベントの設定
	void InitEvent();
};
