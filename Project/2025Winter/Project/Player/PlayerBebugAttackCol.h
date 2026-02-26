#pragma once

#include "MyLibrary/Actor/AttackCol.h"

#include "Project/CSV/PlayerAttackData.h"

#include <list>

class Player;
class EffekseerEffect;
struct HitActor;

// デバッグ用当たり判定(プレイヤー攻撃)
// 全域に1フレーム出す
// 使用用途限られすぎじゃない？
class PlayerDebugEliminateAttackCol : public AttackCol, public std::enable_shared_from_this<PlayerDebugEliminateAttackCol>
{
public:

	void Init();

	void Update() override;
	void Draw() const override;

	void CommitMove() override;

	void OnCollisionEnter(std::shared_ptr<Actor> other) override;

private:

	int m_frame = 0;
};

