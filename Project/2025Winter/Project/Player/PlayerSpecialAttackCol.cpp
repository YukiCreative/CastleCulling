#include "PlayerSpecialAttackCol.h"

#include "MyLibrary/Physics/Collider/SphereCollider.h"
#include "MyLibrary/Physics/Collidable.h"
#include "MyLibrary/Physics/Rigid.h"
#include "MyLibrary/Effect/EffectManager.h"
#include "MyLibrary/Effect/EffekseerEffect.h"
#include "MyLibrary/Sound/SoundManager.h"

#include "Project/Enemy/Enemy.h"

#include "Player.h"
#include "PlayerAttackColHitActor.h"

namespace
{
	// 必殺技範囲
	constexpr float kRadius = 1000.0f;
	const std::string kAttackSound = "SpecialAttack.mp3";
	const std::string kAttackSound2 = "SpecialAttackSlash.mp3";
}

void PlayerSpecialAttackCol::Init(const SpecialAttackParam& param, const Vector3& pos)
{
	m_kind = ActorKind::kPlayerAttack;

	// なんで毎回定型文を書かなければいけないんだ
	// 誰だこんな仕組み作ったやつ
	auto col = std::make_shared<SphereCollider>();
	col->Init(pos, 0, true, true, kRadius);

	auto rigid = std::make_shared<Rigid>();
	rigid->Init(Vector2::Zero());

	m_collidable = std::make_shared<Collidable>();
	m_collidable->Init(col, rigid);

	m_attackPower = param.attackDamage;
	m_stunPower = param.stunDamage;
	m_knockbackPower = param.knockBack;
	m_lifeTime = param.duration;
	m_hitInterval = param.hitInterval;

	// エフェクト再生
	EffectManager::GetInstance().GenerateEffect("SpecialAttack.efkefc", pos);
	SoundManager::GetInstance().Play(kAttackSound);
	SoundManager::GetInstance().Play(kAttackSound2);
}

void PlayerSpecialAttackCol::Update()
{
	// 設定された時間経過したら消える
	m_tick += TimeScale::GetInstance().GetTimeScale();

	if (m_tick > m_lifeTime)
	{
		Destroy();
		return;
	}

	// 当たった敵の再判定カウントを進める
	std::list<std::shared_ptr<HitActor>> rest;
	for (auto& hit : m_hitActors)
	{
		hit->tick -= TimeScale::GetInstance().GetTimeScale();

		// 一定時間が経過したActorは再びこの攻撃判定を食らうようになる
		if (hit->tick < 0.0f) continue;

		// 残ったやつ
		rest.emplace_back(hit);
	}
	// 更新
	m_hitActors = rest;
}

void PlayerSpecialAttackCol::Draw() const
{
	// 当たり判定だけなので描画なし
}

void PlayerSpecialAttackCol::CommitMove()
{
	// 初期値から動かなくていい
}

void PlayerSpecialAttackCol::OnCollisionStay(std::shared_ptr<Actor> other)
{
	// 敵と当たったなら
	if (other->GetKind() == ActorKind::kEnemy)
	{
		// すでにそいつにダメージを負わせていないかチェック
		// そうならスキップ
		for (auto& hit : m_hitActors)
		{
			// weak_ptrの都合上std::findが使えないんですよね
			if (hit->actor.expired()) continue;

			if (hit->actor.lock() == other) return;
		}

		// そいつにダメージ
		auto enemy = std::static_pointer_cast<Enemy>(other);
		enemy->OnDamage(shared_from_this());

		// 当たった敵を記憶
		m_hitActors.emplace_back(std::make_shared<HitActor>(m_hitInterval, other));
	}
}
