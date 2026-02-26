#include "FlyingZakoAttackCol.h"

#include "MyLibrary/Physics/Collider/CapsuleCollider.h"
#include "MyLibrary/Physics/Rigid.h"
#include "MyLibrary/Physics/Collidable.h"
#include "MyLibrary/Effect/EffectManager.h"
#include "MyLibrary/Effect/EffekseerEffect.h"
#include "MyLibrary/Geometry/Geometry.h"

#include "Project/Player/Player.h"

#include "FlyingZako.h"

namespace
{
	constexpr float kLifeSpan = 120.0f;
	constexpr float kColLength = 300.0f;
	constexpr float kColRadius = 30.0f;
	constexpr float kDamage = 25.0f;

	const std::string kEffectName = "Laser01.efkefc";
}

FlyingZakoAttackCol::FlyingZakoAttackCol()
{
}

void FlyingZakoAttackCol::Init(std::weak_ptr<FlyingZako> parent)
{
	m_kind = ActorKind::kEnemyAttack;
	m_attackPower = kDamage;

	// カプセルの当たり判定
	auto col = std::make_shared<CapsuleCollider>();
	col->Init(m_pos, m_pos, 0, true, false, kColRadius);

	auto rigid = std::make_shared<Rigid>();
	rigid->Init(Vector2::Zero());

	m_collidable = std::make_shared<Collidable>();
	m_collidable->Init(col, rigid);

	m_parent = parent;

	// エフェクト生成
	m_effect = EffectManager::GetInstance().GenerateEffect(kEffectName, m_pos);
}

void FlyingZakoAttackCol::Update()
{
	if (m_parent.expired()) return;

	// 発生元が攻撃状態をキャンセルされたらこいつは消える
	if (!m_parent.lock()->IsAttacking())
	{
		if (m_effect.expired())
		{
			m_effect.lock()->Kill();
		}
		Destroy();
		return;
	}

	// 一定フレーム経ったら消える
	if (m_time > kLifeSpan)
	{
		Destroy();
		return;
	}

	m_time += TimeScale::GetInstance().GetTimeScale();
}

void FlyingZakoAttackCol::Draw() const
{
	// ここでは何も描画しない
	// エフェクトを表示させるので
}

void FlyingZakoAttackCol::CommitMove()
{
	if (m_parent.expired()) return;

	m_pos = m_parent.lock()->GetAttackRigPos();

	// 発生元のFlyingZakoのボーンの位置と向きを反映
	static_cast<CapsuleCollider&>(m_collidable->GetCol()).SetPos(m_pos, m_pos + m_parent.lock()->GetAttakDir() * kColLength);

	// エフェクトの位置と向きも設定する
	if (m_effect.expired()) return;
	m_effect.lock()->SetPos(m_pos);

	// 回転
	
	m_effect.lock()->SetRotate(m_parent.lock()->GetAttackRigMat());

}

void FlyingZakoAttackCol::OnCollisionEnter(std::shared_ptr<Actor> actor)
{
	// プレイヤーに当たったなら
	if (actor->GetKind() == ActorKind::kPlayer)
	{
		auto player = m_parent.lock()->GetPlayer();

		// プレイヤーが無敵なら処理しない
		if (player->IsInvincible()) return;

		// プレイヤーにダメージ
		player->OnDamage(shared_from_this());
	}
}
