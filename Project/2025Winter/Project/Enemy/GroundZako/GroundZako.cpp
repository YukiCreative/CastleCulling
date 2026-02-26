#include "GroundZako.h"
#include "GroundZakoIdle.h"
#include "GroundZakoDamage.h"
#include "GroundZakoDeath.h"
#include "GroundZakoBreak.h"
#include "GroundZakoKnockUp.h"
#include "GroundZakoAttackCol.h"

#include "MyLibrary/Physics/Collidable.h"
#include "MyLibrary/Physics/Collider/CapsuleCollider.h"
#include "MyLibrary/Physics/Rigid.h"
#include "MyLibrary/Model/AnimationModel.h"
#include "MyLibrary/Model/Model.h"
#include "MyLibrary/Model/TransparentDraw.h"
#include "MyLibrary/Geometry/Geometry.h"
#include "MyLibrary/Shader/ShaderDraw.h"
#include "MyLibrary/Effect/EffectManager.h"
#include "MyLibrary/Effect/EffekseerEffect.h"
#include "MyLibrary/Sound/SoundManager.h"

#include "Project/CSV/BattleObjectStatus.h"
#include "Project/UI/Controller/EnemyUI.h"

#include <DxLib.h>
#include <EffekseerForDXLib.h>

namespace
{
	const std::string kModelName = "Tori";
	const std::string kAttackRigName = "diatryma_tongue03";
	constexpr float kMaxHp = 2000.0f;
	constexpr float kMaxStunPoint = 1.0f;
	constexpr int kWeight = 10;
	const Vector3 kColStartOffset = {0.0f, 110.0f, 0.0f};
	const Vector3 kColEndOffset = {0.0f, 120.0f, 0.0f};
	constexpr float kRadius = 100.0f;
	const Vector2 kDefaultDrag = { 0.15f, 0.01f };
	const Vector3 kLockOnOffset = { 0.0f, 100.0f, 0.0f };
	const Vector3 kHPUIOffset = {0.0f, 300.0f, 0.0f};

	// 攻撃
	// 正規分布のパラメータ
	// 平均
	constexpr float kAttackAverage = 200.0f;
	// 偏差
	constexpr float kAttackDeviation = 30.0f;

	const std::string kDamageSound = "ToriRoar1.wav";
	const std::string kDeathSound = "ToriRoar2.wav";
}

std::normal_distribution<> GroundZako::s_attackDist(kAttackAverage, kAttackDeviation);

void GroundZako::Init(const BattleObjectStatus& status)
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

	m_state = std::make_shared<StateMachine<GroundZako>>();
	m_state->Init(std::static_pointer_cast<GroundZako>(shared_from_this()), std::make_shared<GroundZakoIdle>());
}

void GroundZako::Update()
{
	m_state->Update();
	m_model->Update();
	UpdateEnemy();

	m_enemyUI->Update();

	// エフェクトがあるなら
	if (!m_cautionEffect.expired())
	{
		// 攻撃の位置に持っていく
		m_cautionEffect.lock()->SetPos(GetAttackRigPos());
	}
}

void GroundZako::Draw() const
{
	//ShaderDraw::DrawModel(m_model, m_psH, m_vsH);
	TransparentDraw::GetInstance().AddDraw(m_model->GetModel());
	//m_model->Draw();
}

void GroundZako::CommitMove()
{
	m_pos += m_collidable->UpdateRigid();

	static_cast<CapsuleCollider&>(m_collidable->GetCol()).SetPos(m_pos + kColStartOffset, m_pos + kColEndOffset);

	m_model->SetPos(m_pos + m_modelVibrateOffset);
}

void GroundZako::ChangeStateDamage()
{
	m_state->ChangeState(std::make_shared<GroundZakoDamage>());
	// 鳴き声
	SoundManager::GetInstance().Play(kDamageSound, 10000);
}

void GroundZako::ChangeStateDeath()
{
	m_state->ChangeState(std::make_shared<GroundZakoDeath>());
	// 断末魔
	SoundManager::GetInstance().Play(kDeathSound, 10000);

	// エフェクト
	GenerateDeathEffect();
}

void GroundZako::ChangeStateBreak()
{
	m_state->ChangeState(std::make_shared<GroundZakoBreak>());
	// 鳴き声
	SoundManager::GetInstance().Play(kDamageSound, 10000);
}

void GroundZako::ChangeStateIdle()
{
	m_state->ChangeState(std::make_shared<GroundZakoIdle>());
}

void GroundZako::ChangeStateKnockUp()
{
	m_state->ChangeState(std::make_shared<GroundZakoKnockUp>());
	// 鳴き声
	SoundManager::GetInstance().Play(kDamageSound, 10000);
}

float GroundZako::GetColRadius()
{
	return kRadius;
}

Vector3 GroundZako::GetHPUIPos()
{
	return m_pos + kHPUIOffset;
}

Vector3 GroundZako::GetLockOnOffset()
{
	return kLockOnOffset;
}

void GroundZako::GenerateAtatckCol()
{
	auto col = std::make_shared<GroundZakoAttackCol>();
	col->Init(std::static_pointer_cast<GroundZako>(shared_from_this()));
	SpawnActor(col);
}

const Vector3 GroundZako::GetAttackRigPos() const
{
	return m_model->GetFramePosition(kAttackRigName);
}

const float GroundZako::GetAttackInterval() const
{
	return static_cast<float>(s_attackDist(MyRandom::GetInstance().GetRandomEngine()));
}
