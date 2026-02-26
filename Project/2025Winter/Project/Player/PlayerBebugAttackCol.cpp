#include "PlayerBebugAttackCol.h"

#include "MyLibrary/Physics/Collider/SphereCollider.h"
#include "MyLibrary/Physics/Collidable.h"
#include "MyLibrary/Physics/Rigid.h"
#include "MyLibrary/Effect/EffectManager.h"
#include "MyLibrary/Effect/EffekseerEffect.h"
#include "MyLibrary/Sound/SoundManager.h"

#include "Project/Enemy/Enemy.h"

#include "Player.h"
#include "PlayerAttackColHitActor.h"

void PlayerDebugEliminateAttackCol::Init()
{
	// AttackParamを設定
	m_attackPower = 9999999.0f;
	m_pos = Vector3::Zero();

	auto col = std::make_shared<SphereCollider>();
	col->Init(m_pos, 0, true, true, 9999999.0f);
	auto rigid = std::make_shared<Rigid>();
	rigid->Init({0.0f, 0.0f});

	m_collidable = std::make_shared<Collidable>();
	m_collidable->Init(col, rigid);
}

void PlayerDebugEliminateAttackCol::Update()
{
	// 1フレーム経過したら消える
	if (m_frame)
	{
		Destroy();
		return;
	}

	++m_frame;
}

void PlayerDebugEliminateAttackCol::Draw() const
{
}

void PlayerDebugEliminateAttackCol::CommitMove()
{
}

void PlayerDebugEliminateAttackCol::OnCollisionEnter(std::shared_ptr<Actor> other)
{
	// 敵なら
	if (other->GetKind() == ActorKind::kEnemy)
	{
		// そいつにダメージ
		auto enemy = std::static_pointer_cast<Enemy>(other);
		enemy->OnDamage(shared_from_this());
	}
}
