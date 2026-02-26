#include "EnemyBossChargeCol.h"

#include "MyLibrary/Physics/Collider/CapsuleCollider.h"
#include "MyLibrary/Physics/Rigid.h"
#include "MyLibrary/Physics/Collidable.h"
#include "MyLibrary/Effect/EffectManager.h"
#include "MyLibrary/Effect/EffekseerEffect.h"
#include "MyLibrary/Geometry/Geometry.h"

#include "Project/Player/Player.h"

#include "EnemyBoss.h"

#include <DxLib.h>

namespace
{
	constexpr float kColRadius = 400.0f;
	constexpr float kDamage = 25.0f;

	const Vector3 kKnockbackPower = { 0.0f, 0.0f, 50.0f };
}

EnemyBossChargeCol::EnemyBossChargeCol()
{
}

void EnemyBossChargeCol::Init(std::weak_ptr<EnemyBoss> parent)
{
	m_kind = ActorKind::kNone;
	m_attackPower = kDamage;
	m_knockbackPower = kKnockbackPower;

	m_parent = parent;

	// カプセルの当たり判定
	auto col = std::make_shared<CapsuleCollider>();
	col->Init(m_pos, m_pos, 0, true, true, kColRadius);

	auto rigid = std::make_shared<Rigid>();
	rigid->Init(Vector2::Zero());

	m_collidable = std::make_shared<Collidable>();
	m_collidable->Init(col, rigid);
}

void EnemyBossChargeCol::Update()
{
}

void EnemyBossChargeCol::Draw() const
{
}

void EnemyBossChargeCol::CommitMove()
{
}

void EnemyBossChargeCol::OnCollisionEnter(std::shared_ptr<Actor> actor)
{
	// 攻撃中でないなら処理しない
	if (!m_isAttacking) return;

	// 攻撃中、プレイヤーに当たったら
	if (actor->GetKind() == ActorKind::kPlayer)
	{
		auto player = std::static_pointer_cast<Player>(actor);

		// プレイヤーが無敵なら処理しない
		if (player->IsInvincible()) return;

		// プレイヤーを吹き飛ばす
		m_parent.lock()->KnockbackPlayer(m_pos, m_knockbackPower);

		// プレイヤーにダメージ
		m_parent.lock()->GetPlayer()->OnDamage(shared_from_this());
	}
}

void EnemyBossChargeCol::SetTransform(const Vector3& startPos, const Vector3& endPos)
{
	// 一応
	m_pos = startPos;

	auto& capsule = static_cast<CapsuleCollider&>(m_collidable->GetCol());

	// 位置設定
	capsule.SetPos(startPos, endPos);
}

void EnemyBossChargeCol::EnableAttack()
{
	m_isAttacking = true;

	m_kind = ActorKind::kEnemyAttack;
}

void EnemyBossChargeCol::DisableAttack()
{
	m_isAttacking = false;
	// ActorKindを書き換えてPlayerのジャスト回避判定に引っかからないようにする
	m_kind = ActorKind::kNone;
}