#pragma once

#include "MyLibrary/Utility/StateMachine.h"

class Player;
class PostEffectVignette;

// アニメーションや状態遷移のタイミングが違う
class PlayerHardDamage : public StateNode<Player>
{
public:

	void OnEntry() override;
	void OnUpdate() override;
	void OnLeave() override;

private:

	// 回避先行入力
	bool m_dodgeBuffer = false;

	// 起き上がり時間計測
	float m_getUpTimer = 0.0f;

	std::shared_ptr<PostEffectVignette> m_vignette;
};

