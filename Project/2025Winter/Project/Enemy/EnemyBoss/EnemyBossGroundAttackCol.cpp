#include "EnemyBossGroundAttackCol.h"

#include "MyLibrary/Physics/Collider/SphereCollider.h"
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
	const Vector3 kKnockbackPower = {0.0f, 0.0f, 50.0f };

	constexpr float kLifeSpan = 20.0f;

	constexpr float kRadius = 1000.0f;

	constexpr float kDamage = 20.0f;

	const std::string kEffectName = "BossShockWave.efkefc";
}

void EnemyBossGroundAttackCol::Init(std::weak_ptr<EnemyBoss> parent)
{
	m_parent = parent;
	m_kind = ActorKind::kEnemyAttack;
	// ボスの足元に生成
	m_pos = m_parent.lock()->GetPos();

	// 球体の当たり判定
	auto col = std::make_shared<SphereCollider>();
	col->Init(m_pos, 0, true, true, kRadius);

	auto rigid = std::make_shared<Rigid>();
	rigid->Init(Vector2::Zero());

	m_collidable = std::make_shared<Collidable>();
	m_collidable->Init(col, rigid);

	m_attackPower = kDamage;
	m_knockbackPower = kKnockbackPower;

	EffectManager::GetInstance().GenerateEffect(kEffectName, m_pos);
}

void EnemyBossGroundAttackCol::Update()
{
	// 寿命が切れたら消える
	if (m_time > kLifeSpan)
	{
		Destroy();
		return;
	}

	m_time += TimeScale::GetInstance().GetTimeScale();
}

void EnemyBossGroundAttackCol::Draw() const
{
}

void EnemyBossGroundAttackCol::CommitMove()
{
}

void EnemyBossGroundAttackCol::OnCollisionEnter(std::shared_ptr<Actor> actor)
{
	// プレイヤーなら
	// ダメージ
	if (actor->GetKind() == ActorKind::kPlayer)
	{
		auto player = std::static_pointer_cast<Player>(actor);

		// プレイヤーが無敵なら処理しない
		if (player->IsInvincible()) return;

		// プレイヤーノックバック
		m_parent.lock()->KnockbackPlayer(m_pos, m_knockbackPower);

		player->OnDamage(shared_from_this());
		return;
	}
}
