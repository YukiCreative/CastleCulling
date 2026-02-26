#include "EnemyBossArmCol.h"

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
	constexpr float kColLength = 200.0f;
	constexpr float kColRadius = 80.0f;
	constexpr float kDamage = 25.0f;

	constexpr float kKnockbackPower = 10.0f;
}

EnemyBossArmCol::EnemyBossArmCol()
{
}

void EnemyBossArmCol::Init(std::weak_ptr<EnemyBoss> parent)
{
	m_kind = ActorKind::kNone;
	m_attackPower = kDamage;

	m_parent = parent;

	// カプセルの当たり判定
	auto col = std::make_shared<CapsuleCollider>();
	col->Init(m_pos, m_pos, 0, true, true, kColRadius);

	auto rigid = std::make_shared<Rigid>();
	rigid->Init(Vector2::Zero());

	m_collidable = std::make_shared<Collidable>();
	m_collidable->Init(col, rigid);
}

void EnemyBossArmCol::Update()
{
}

void EnemyBossArmCol::Draw() const
{
}

void EnemyBossArmCol::CommitMove()
{
}

void EnemyBossArmCol::OnCollisionEnter(std::shared_ptr<Actor> actor)
{
	// 攻撃中でないなら処理しない
	if (!m_isAttacking) return;

	// 攻撃中、プレイヤーに当たったら
	if (actor->GetKind() == ActorKind::kPlayer)
	{
		// プレイヤーを吹き飛ばす
		// ダメージ処理はplayer側でやっていた
		auto player = std::static_pointer_cast<Player>(actor);

		// プレイヤーが無敵なら処理しない
		if (player->IsInvincible()) return;

		const Vector3 enemyToPlayerN = (m_parent.lock()->GetPlayer()->GetPos().XZ() - m_parent.lock()->GetPos().XZ()).GetNormalize();
		player->AddVel(enemyToPlayerN * kKnockbackPower);

		// プレイヤーにダメージ
	    m_parent.lock()->GetPlayer()->OnDamage(shared_from_this());
	}
}

void EnemyBossArmCol::SetTransform(DxLib::tagMATRIX& mat)
{
	m_pos = MGetTranslateElem(mat);

	auto& capsule = static_cast<CapsuleCollider&>(m_collidable->GetCol());
	Vector3 dir = { mat.m[1][0],mat.m[1][1] ,mat.m[1][2] };
	dir.Normalize();

	// 腕に合うようにカプセルを設置
	capsule.SetPos(m_pos, m_pos + dir * kColLength);
}

void EnemyBossArmCol::EnableAttack()
{
	m_isAttacking = true;

	m_kind = ActorKind::kEnemyAttack;
}

void EnemyBossArmCol::DisableAttack()
{
	m_isAttacking = false;

	m_kind = ActorKind::kNone;
}
