#include "EnemyBoss.h"

#include "MyLibrary/Physics/Collidable.h"
#include "MyLibrary/Physics/Collider/CapsuleCollider.h"
#include "MyLibrary/Physics/Collider/MeshCollider.h"
#include "MyLibrary/Physics/Rigid.h"
#include "MyLibrary/Model/AnimationModel.h"
#include "MyLibrary/Geometry/Geometry.h"
#include "MyLibrary/Utility/MyRandom.h"
#include "MyLibrary/Actor/ActorController.h"
#include "MyLibrary/Effect/EffectManager.h"
#include "MyLibrary/Effect/EffekseerEffect.h"
#include "MyLibrary/Scene/SceneController.h"

#include "Project/CSV/BattleObjectStatus.h"
#include "Project/Player/Player.h"
#include "Project/Scene/SceneResult.h"
#include "Project/UI/Controller/EnemyUI.h"
#include "Project/UI/Controller/BossUI.h"

#include "EnemyBossLook.h"
#include "EnemyBossArmCol.h"
#include "EnemyBossGroundAttackCol.h"
#include "EnemyBossChargeCol.h"
#include "EnemyBossDeath.h"
#include "EnemyBossBreak.h"

#include <DxLib.h>

namespace
{
	const std::string kModelName = "Boss";
	const std::string kRightArmRigName = "mixamorig:RightForeArm";
	const std::string kLeftArmRigName = "mixamorig:LeftForeArm";
	const std::string kCautionEffectRigPos = "mixamorig:Jaw";
	const std::string kChargeEffectName = "BossCharge.efkefc";

	constexpr float kColRadius = 350.0f;
	const Vector3 kColStartOffset = { 0.0f, kColRadius, 0.0f };
	const Vector3 kColEndOffset = { 0.0f, 600.0f, 0.0f };
	constexpr int kWeight = 1000;

	const Vector2 kDrag = { 0.1f, 0.01f };

	const Vector3 kLockOnOffset = {0.0f, 1000.0f, 0.0f};
	// 使わないかも 
	const Vector3 kHPUIOffset = { 0.0f, 1000.0f, 0.0f };

	constexpr float kAttackAverage = 300.0f;
	constexpr float kAttackDeviation = 60.0f;

	constexpr float kMaxHP = 5000.0f;
	constexpr float kMaxStunPoint = 10.0f;

	constexpr float kModelRotateSpeed = -0.1f;
}

std::normal_distribution<> EnemyBoss::s_attackDist(kAttackAverage, kAttackDeviation);

void EnemyBoss::Init(const BattleObjectStatus& status)
{
	m_pos = status.pos;

	m_name = "Boss";

	m_hitPoint.Init(kMaxHP);
	m_stunPoint.Init(kMaxStunPoint);

	// この辺のステータス適用も各Enemyで重複してるんだよな
	// 手を加えるべきか?
	m_model = std::make_shared<AnimationModel>();
	m_model->Init(kModelName, 30.0f);
	m_model->RotateUpVecX(status.euler.x * Geometry::kDegToRad);
	m_model->RotateUpVecY(status.euler.y * Geometry::kDegToRad);
	m_model->RotateUpVecZ(status.euler.z * Geometry::kDegToRad);

	m_model->SetScale(status.scale);

	auto col = std::make_shared<CapsuleCollider>();
	col->Init(m_pos + kColStartOffset, m_pos + kColEndOffset, kWeight, false, false, kColRadius);

	auto rigid = std::make_shared<Rigid>();
	rigid->Init(kDrag);

	m_collidable = std::make_shared<Collidable>();
	m_collidable->Init(col, rigid);

	// ステートの初期化
	m_state = std::make_shared<StateMachine<EnemyBoss>>();
	m_state->Init(std::static_pointer_cast<EnemyBoss>(shared_from_this()), std::make_shared<EnemyBossLook>());

	// 当たり判定

	m_armCol[0] = std::make_shared<EnemyBossArmCol>();
	m_armCol[0]->Init(std::static_pointer_cast<EnemyBoss>(shared_from_this()));
	m_armCol[1] = std::make_shared<EnemyBossArmCol>();
	m_armCol[1]->Init(std::static_pointer_cast<EnemyBoss>(shared_from_this()));
	SpawnActor(m_armCol[0]);
	SpawnActor(m_armCol[1]);

	m_chargeCol = std::make_shared<EnemyBossChargeCol>();
	m_chargeCol->Init(std::static_pointer_cast<EnemyBoss>(shared_from_this()));
	SpawnActor(m_chargeCol);

	// 打ち上げ攻撃を受けない
	m_isUndaunted = true;

	// UI初期化
	m_bossUI = std::make_shared<BossUI>();
	m_bossUI->Init(weak_from_this(), m_ui.lock());
}

void EnemyBoss::Update()
{
	m_model->Update();
	m_state->Update();

	UpdateEnemy();

	m_enemyUI->Update();
	m_bossUI->Update();

	// エフェクトがあるなら
	if (!m_cautionEffect.expired())
	{
		// 攻撃の位置に持っていく
		m_cautionEffect.lock()->SetPos(GetAttackCautionRigPos());
	}
}

void EnemyBoss::Draw() const
{
	m_model->Draw();
}

void EnemyBoss::CommitMove()
{
	m_pos += m_collidable->UpdateRigid();

	static_cast<CapsuleCollider&>(m_collidable->GetCol()).SetPos(m_pos + kColStartOffset, m_pos + kColEndOffset);
	m_model->SetPos(m_pos + m_modelVibrateOffset);

	// 当たり判定の位置を設定
	auto rightArmMat = m_model->GetFrameMatrix(kRightArmRigName);
	auto leftArmMat = m_model->GetFrameMatrix(kLeftArmRigName);
	m_armCol[0]->SetTransform(rightArmMat);
	m_armCol[1]->SetTransform(leftArmMat);
	// 自分の押し戻し判定と同じ位置に設置
	m_chargeCol->SetTransform(m_pos + kColStartOffset, m_pos + kColEndOffset);

	// もし突進用のエフェクトが存在するなら
	// そいつを自分の前に持ってくる
	if (!m_chargeEffect.expired())
	{
		auto rotMat = MGetRotVec2(Vector3::Foward(), GetDirXZ());
		m_chargeEffect.lock()->SetPos(m_pos + VTransformSR(Vector3{0.0f, 200.0f, -500.0f}, rotMat));
	}
}

void EnemyBoss::ChangeStateDamage()
{
}

void EnemyBoss::ChangeStateDeath()
{
	OnDead();
	m_state->ChangeState(std::make_shared<EnemyBossDeath>());
}

void EnemyBoss::ChangeStateBreak()
{
	m_state->ChangeState(std::make_shared<EnemyBossBreak>());
}

void EnemyBoss::ChangeStateIdle()
{
}

void EnemyBoss::ChangeStateKnockUp()
{
}

float EnemyBoss::GetColRadius()
{
	return 200.0f;
}

Vector3 EnemyBoss::GetHPUIPos()
{
	return m_pos + kHPUIOffset;
}

Vector3 EnemyBoss::GetLockOnOffset()
{
	return kLockOnOffset;
}

void EnemyBoss::EnableArmCol()
{
	m_armCol[0]->EnableAttack();
	m_armCol[1]->EnableAttack();
}

void EnemyBoss::DisableArmCol()
{
	m_armCol[0]->DisableAttack();
	m_armCol[1]->DisableAttack();
}

void EnemyBoss::EnableChargeCol()
{
	m_chargeCol->EnableAttack();
}

void EnemyBoss::DisableChargeCol()
{
	m_chargeCol->DisableAttack();
}

const Vector3 EnemyBoss::GetAttackCautionRigPos() const
{
	return m_model->GetFramePosition(kCautionEffectRigPos);
}

void EnemyBoss::GenerateGroundAttackCol()
{
	auto attackCol = std::make_shared<EnemyBossGroundAttackCol>();
	attackCol->Init(std::static_pointer_cast<EnemyBoss>(shared_from_this()));
	SpawnActor(attackCol);
}

void EnemyBoss::EnableChargeEffect()
{
	m_chargeEffect = EffectManager::GetInstance().GenerateEffect(kChargeEffectName, m_pos);
	// エフェクトを自分の向きに回転
	auto mat = MGetRotVec2(Vector3::Right(), GetDirXZ());
	mat = MMult(mat, MGetTranslate(m_pos));
	m_chargeEffect.lock()->SetRotate(mat);
}

void EnemyBoss::DisableChargeEffect()
{
	if (m_chargeEffect.expired()) return;

	m_chargeEffect.lock()->Kill();
}

void EnemyBoss::GenerateGroundAttackRangePreview()
{
	auto groundAreaEffect = EffectManager::GetInstance().GenerateEffect("GroundDamageRange.efkefc", m_pos);
	groundAreaEffect.lock()->SetDynamicParam(10.0f, 0.0f, 0.0f, 60.0f);
}

void EnemyBoss::OnDead()
{
	m_armCol[0]->Destroy();
	m_armCol[1]->Destroy();
	m_chargeCol->Destroy();
}