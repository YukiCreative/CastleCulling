#include "GroundElite.h"

#include "MyLibrary/Physics/Collidable.h"
#include "MyLibrary/Physics/Collider/CapsuleCollider.h"
#include "MyLibrary/Physics/Rigid.h"
#include "MyLibrary/Model/AnimationModel.h"
#include "MyLibrary/Geometry/Geometry.h"

#include "Project/CSV/BattleObjectStatus.h"

#include "GroundEliteIdle.h"
#include "GroundEliteDamage.h"
#include "GroundEliteDeath.h"

#include <DxLib.h>

namespace
{
	const std::string kModelName = "Data/Model/Elite.mv1";
	const std::string kAttackRigName = "diatryma_tongue03";
	constexpr float kMaxHp = 5000.0f;
	constexpr float kMaxStunPoint = 500.0f;
	constexpr int kWeight = 15;
	const Vector3 kColStartOffset = { 0.0f, 110.0f, 0.0f };
	const Vector3 kColEndOffset = { 0.0f, 120.0f, 0.0f };
	constexpr float kRadius = 300.0f;
	const Vector2 kDefaultDrag = { 0.15f, 0.01f };
	const Vector3 kHPUIOffset = { 0.0f, 500.0f, 0.0f };

	// 攻撃
	// 正規分布のパラメータ
	// 平均
	constexpr float kAttackAverage = 200.0f;
	// 偏差
	constexpr float kAttackDeviation = 30.0f;
}

std::normal_distribution<> GroundElite::s_attackDist(kAttackAverage, kAttackDeviation);

void GroundElite::Init(const BattleObjectStatus& status)
{
	m_pos = status.pos;
	m_hitPoint.Init(kMaxHp);
	m_stunPoint.Init(kMaxStunPoint);

	// モデル
	m_model = std::make_shared<AnimationModel>();
	m_model->Init(kModelName, 30.0f);

	m_model->RotateUpVecX(status.euler.x * Geometry::kDegToRad);
	m_model->RotateUpVecY(status.euler.y * Geometry::kDegToRad);
	m_model->RotateUpVecZ(status.euler.z * Geometry::kDegToRad);

	auto col = std::make_shared<CapsuleCollider>();
	col->Init(m_pos + kColStartOffset, m_pos + kColEndOffset, kWeight, false, false, kRadius);
	auto rigid = std::make_shared<Rigid>();
	rigid->Init(kDefaultDrag);

	m_collidable = std::make_shared<Collidable>();
	m_collidable->Init(col, rigid);

	m_state = std::make_shared<StateMachine<GroundElite>>();
	m_state->Init(std::static_pointer_cast<GroundElite>(shared_from_this()), std::make_shared<GroundEliteIdle>());
}

void GroundElite::Update()
{
	m_state->Update();
	m_model->Update();
	UpdateEnemy();
}

void GroundElite::Draw() const
{
	m_model->Draw();
}

void GroundElite::CommitMove()
{
	m_pos += m_collidable->UpdateRigid();

	static_cast<CapsuleCollider&>(m_collidable->GetCol()).SetPos(m_pos + kColStartOffset, m_pos + kColEndOffset);

	m_model->SetPos(m_pos + m_modelVibrateOffset);
}

float GroundElite::GetColRadius()
{
	return kRadius;
}

Vector3 GroundElite::GetHPUIPos()
{
	return m_pos + kHPUIOffset;
}

void GroundElite::ChangeStateDamage()
{
	m_state->ChangeState(std::make_shared<GroundEliteDamage>());
}

void GroundElite::ChangeStateDeath()
{
	m_state->ChangeState(std::make_shared<GroundEliteDeath>());
}

void GroundElite::ChangeStateBreak()
{
}

void GroundElite::ChangeStateIdle()
{
	m_state->ChangeState(std::make_shared<GroundEliteIdle>());
}

void GroundElite::ChangeStateKnockUp()
{
}
