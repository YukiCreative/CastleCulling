#pragma once
#include "MyLibrary/Actor/AttackCol.h"

#include "Project/CSV/PlayerAttackData.h"

#include <list>

class Player;
class Model;
class EffekseerEffect;
struct HitActor;

// 剣
class PlayerSword : public AttackCol, public std::enable_shared_from_this<PlayerSword>
{
public:
	PlayerSword();
	~PlayerSword();

	void Init(std::weak_ptr<Player> player);

	void Update() override;
	void Draw() const override;

	void CommitMove() override;

	void OnCollisionStay(std::shared_ptr<Actor> other) override;

	void EnableCol(const SwordParam& param);
	void DisableCol();

	// 剣の当たり判定をでかくする
	// 今のところ回避反撃にしか適用しないのでこの形だが、他にも需要があればパラメータを引数に入れさせるようにしよう
	void SetBigSword(const bool bigOrNot);

private:

	// すでに当たったActor
	// これに入っているActorは接触しても攻撃判定しない
	std::list<std::shared_ptr<HitActor>> m_hitActors;
	std::shared_ptr<Model> m_model;
	std::weak_ptr<Player> m_player;
	bool m_isEnable;
	// 剣がでかくなります
	bool m_isBigSword = false;

	// AttackColに入れるべきか否か…
	float m_hitInterval = 0.0f;

	// 今回の攻撃が当たったらどれだけヒットストップするか
	int m_hitStopFrame = 0;
	// あと何フレームヒットストップするか
	int m_hitStopTimer = 0;

	// 軌跡エフェクト
	std::weak_ptr<EffekseerEffect> m_effect;
	// エフェクトの寿命
	float m_effectDuration = 0.0f;
	// 寿命経過を計算する
	float m_effectTimer = 0.0f;

private:

	// clearしてるだけ
	void ResetHitActorList();
};

