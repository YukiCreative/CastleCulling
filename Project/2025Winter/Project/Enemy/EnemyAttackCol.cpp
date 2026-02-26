#include "EnemyAttackCol.h"

#include "MyLibrary/Physics/Collider/SphereCollider.h"
#include "MyLibrary/Physics/Rigid.h"
#include "MyLibrary/Physics/Collidable.h"

void EnemyAttackCol::Init()
{
	m_kind = ActorKind::kEnemyAttack;

	auto col = std::make_shared<SphereCollider>();
	col->Init({ 0.0f, 100.0f, 500.0f }, 0, true, true, 200.0f);

	auto rigid = std::make_shared<Rigid>();
	rigid->Init({0.0f, 0.0f});

	m_collidable = std::make_shared<Collidable>();
	m_collidable->Init(col, rigid);

	m_attackPower = 1.0f;
}

void EnemyAttackCol::Update()
{
}

void EnemyAttackCol::Draw() const
{
}

void EnemyAttackCol::CommitMove()
{
}
