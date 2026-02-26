#include "PlayerDodgeCol.h"

#include "MyLibrary/Physics/Collider/SphereCollider.h"
#include "MyLibrary/Physics/Rigid.h"
#include "MyLibrary/Physics/Collidable.h"

namespace
{
	constexpr float kRadius = 150.0f;
}

PlayerDodgeCol::PlayerDodgeCol() :
	Actor(false)
{
}

void PlayerDodgeCol::Init()
{
	// ‹…‘Ì‚Ì“–‚½‚è”»’è
	auto col = std::make_shared<SphereCollider>();
	col->Init(Vector3::Zero(), 0, true, true, kRadius);

	auto rigid = std::make_shared<Rigid>();
	rigid->Init({0.0f, 0.0f});

	m_collidable = std::make_shared<Collidable>();
	m_collidable->Init(col, rigid);
}

void PlayerDodgeCol::Update()
{
}

void PlayerDodgeCol::Draw() const
{
}

void PlayerDodgeCol::OnCollisionEnter(std::shared_ptr<Actor> actor)
{
	// “G‚ÌUŒ‚‚ÆÚG‚µ‚½‚ç
	if (actor->GetKind() == ActorKind::kEnemyAttack)
	{
		m_isHitEnemyAttackInThisFrame = true;
	}
}

void PlayerDodgeCol::OnCollisionStay(std::shared_ptr<Actor> actor)
{
	// 2ƒtƒŒ[ƒ€ˆÈ~‚à

	// “G‚ÌUŒ‚‚ÆÚG‚µ‚½‚ç
	if (actor->GetKind() == ActorKind::kEnemyAttack)
	{
		m_isHitEnemyAttackInThisFrame = true;
	}
}

void PlayerDodgeCol::CommitMove()
{
	m_collidable->SetPos(m_pos);
}
