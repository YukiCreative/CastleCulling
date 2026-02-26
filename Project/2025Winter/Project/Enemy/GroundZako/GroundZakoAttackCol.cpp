#include "GroundZakoAttackCol.h"

#include "MyLibrary/Physics/Collider/SphereCollider.h"
#include "MyLibrary/Physics/Rigid.h"
#include "MyLibrary/Physics/Collidable.h"

#include "Project/Player/Player.h"

#include "GroundZako.h"

namespace
{
	constexpr float kLifeTime = 10.0f;

	constexpr float kDamage = 10.0f;

	constexpr float kRadius = 100.0f;
}

GroundZakoAttackCol::GroundZakoAttackCol() :
	AttackCol()
{
}

void GroundZakoAttackCol::Init(std::weak_ptr<GroundZako> parent)
{
	m_kind = ActorKind::kEnemyAttack;

	m_parent = parent;

	auto col = std::make_shared<SphereCollider>();
	col->Init(Vector3::Zero(), 0, true, true, kRadius);

	auto rigid = std::make_shared<Rigid>();
	rigid->Init({ 0.0f, 0.0f });

	m_collidable = std::make_shared<Collidable>();
	m_collidable->Init(col, rigid);

	m_attackPower = kDamage;
}

void GroundZakoAttackCol::Update()
{
	// 一定時間たったら消える
	if (m_time > kLifeTime)
	{
		Destroy();
		return;
	}

	m_time += TimeScale::GetInstance().GetTimeScale();
}

void GroundZakoAttackCol::Draw() const
{
}

void GroundZakoAttackCol::CommitMove()
{
	// 毎フレーム自分の親の特定のボーンに張り付く
	m_pos = m_parent.lock()->GetAttackRigPos();

	m_collidable->SetPos(m_pos);
}

void GroundZakoAttackCol::OnCollisionEnter(std::shared_ptr<Actor> actor)
{
	// プレイヤーに当たったなら
	if (actor->GetKind() == ActorKind::kPlayer)
	{
		auto player = m_parent.lock()->GetPlayer();

		// プレイヤーが無敵ならスキップ
		if (player->IsInvincible()) return;
		
		// プレイヤーにダメージ
		player->OnDamage(shared_from_this());
	}
}
