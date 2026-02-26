#pragma once

#include "MyLibrary/Actor/AttackCol.h"

#include "Project/CSV/PlayerAttackData.h"

#include <list>

class Player;
class EffekseerEffect;
struct HitActor;

// プレイヤーの必殺技用の当たり判定
class PlayerSpecialAttackCol : public AttackCol, public std::enable_shared_from_this<PlayerSpecialAttackCol>
{
public:

	void Init(const SpecialAttackParam& param, const Vector3& pos);

	void Update() override;
	void Draw() const override;

	void CommitMove() override;

	void OnCollisionStay(std::shared_ptr<Actor> other) override;

private:

	// すでに当たったActor
	// これに入っているActorは接触しても攻撃判定しない
	std::list<std::shared_ptr<HitActor>> m_hitActors;
	std::weak_ptr<Player> m_player;

	float m_hitInterval = 0.0f;

	// 軌跡エフェクト
	std::weak_ptr<EffekseerEffect> m_effect;

	// 時間測る
	float m_tick = 0.0f;
	// 消えるまで
	float m_lifeTime = 0.0f;
};

