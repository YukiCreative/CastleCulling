#include "FlyingZako.h"

#include "MyLibrary/Physics/Collidable.h"
#include "MyLibrary/Physics/Collider/CapsuleCollider.h"
#include "MyLibrary/Physics/Collider/MeshCollider.h"
#include "MyLibrary/Physics/Rigid.h"
#include "MyLibrary/Model/AnimationModel.h"
#include "MyLibrary/Geometry/Geometry.h"
#include "MyLibrary/Utility/MyRandom.h"
#include "MyLibrary/Actor/ActorController.h"
#include "MyLibrary/Effect/EffekseerEffect.h"
#include "MyLibrary/Effect/EffectManager.h"
#include "MyLibrary/Sound/SoundManager.h"
#include "MyLibrary/Sound/Sound.h"

#include "Project/CSV/BattleObjectStatus.h"
#include "Project/Player/Player.h"
#include "Project/UI/Controller/EnemyUI.h"

#include "FlyingZakoDamage.h"
#include "FlyingZakoDeath.h"
#include "FlyingZakoIdle.h"
#include "FlyingZakoBreak.h"
#include "FlyingZakoAttackCol.h"

#include <DxLib.h>

namespace
{
	const std::string kModelName = "Wyvern";
	const std::string kAttackRigName = "dragon_tongue_02";

	// 球体の当たり判定がよさそう
	// でも球体の当たり判定バグったままなのでカプセルで代用
	const Vector3 kColStartOffset = {0.0f, 90.0f, 0.0f};
	const Vector3 kColEndOffset = { 0.0f, 100.0f, 0.0f };
	constexpr float kColRadius = 120.0f;

	const Vector2 kDefaultDrag = {0.1f, 0.1f};
	const Vector2 kFallDrag = {0.1f, 0.01f};

	const Vector3 kLockOnOffset = {0.0f, 200.0f, 0.0f};
	const Vector3 kHPUIOffset = { 0.0f, 300.0f, 0.0f };

	constexpr float kAttackAverage = 300.0f;
	constexpr float kAttackDeviation = 60.0f;

	constexpr float kMaxHP = 1000.0f;
	constexpr float kMaxStunPoint = 10.0f;

	constexpr float kModelRotateSpeed = -0.1f;

	// 浮上する高度
	constexpr float kFloatHeight = 500.0f;

	const std::string kFlySound = "WyvernFly.wav";
	const std::string kDamageSound = "WyvernRoar1.wav";
	const std::string kDeathSound = "WyvernRoar2.wav";
}

std::normal_distribution<> FlyingZako::s_attackDist(kAttackAverage, kAttackDeviation);

void FlyingZako::Init(const BattleObjectStatus& status)
{
	m_pos = status.pos;

	m_hitPoint.Init(kMaxHP);
	m_stunPoint.Init(kMaxStunPoint);

	m_model = std::make_shared<AnimationModel>();
	m_model->Init(kModelName, 30.0f);

	auto col = std::make_shared<CapsuleCollider>();
	col->Init(m_pos + kColStartOffset, m_pos + kColEndOffset, 10, false, false, kColRadius);

	auto rigid = std::make_shared<Rigid>();
	rigid->Init(kDefaultDrag);

	m_collidable = std::make_shared<Collidable>();
	m_collidable->Init(col, rigid);

	m_collidable->GetRigid().SetUseGravity(false);

	// ステートの初期化
	m_state = std::make_shared<StateMachine<FlyingZako>>();
	m_state->Init(std::static_pointer_cast<FlyingZako>(shared_from_this()), std::make_shared<FlyingZakoIdle>());

	m_flySound = SoundManager::GetInstance().Play(kFlySound, true);
}

void FlyingZako::Update()
{
	m_model->Update();
	m_state->Update();
	UpdateEnemy();

	m_enemyUI->Update();

	// エフェクトがあるなら
	if (!m_cautionEffect.expired())
	{
		// 攻撃の位置に持っていく
		m_cautionEffect.lock()->SetPos(GetAttackRigPos());
	}
}

void FlyingZako::Draw() const
{
	m_model->Draw();
}

void FlyingZako::CommitMove()
{
	m_pos += m_collidable->UpdateRigid();


	static_cast<CapsuleCollider&>(m_collidable->GetCol()).SetPos(m_pos + kColStartOffset, m_pos + kColEndOffset);
	m_model->SetPos(m_pos + m_modelVibrateOffset);
}

void FlyingZako::ChangeStateDamage()
{
	m_state->ChangeState(std::make_shared<FlyingZakoDamage>());

	SoundManager::GetInstance().Play(kDamageSound, 10000);

	if (m_flySound.expired()) return;
	m_flySound.lock()->Stop();
}

void FlyingZako::ChangeStateDeath()
{
	m_state->ChangeState(std::make_shared<FlyingZakoDeath>());

	SoundManager::GetInstance().Play(kDeathSound, 10000);

	// エフェクト
	GenerateDeathEffect();

	if (m_flySound.expired()) return;
	m_flySound.lock()->Stop();
}

void FlyingZako::ChangeStateBreak()
{
	m_state->ChangeState(std::make_shared<FlyingZakoBreak>());

	SoundManager::GetInstance().Play(kDamageSound, 10000);

	if (m_flySound.expired()) return;
	m_flySound.lock()->Stop();
}

void FlyingZako::ChangeStateIdle()
{
	m_state->ChangeState(std::make_shared<FlyingZakoIdle>());
	m_flySound = SoundManager::GetInstance().Play(kFlySound, true);
}

void FlyingZako::ChangeStateKnockUp()
{
	StartKnockUp();
	StartFall();
}

float FlyingZako::GetColRadius()
{
	return 150.0f;
}

Vector3 FlyingZako::GetHPUIPos()
{
	return m_pos + kHPUIOffset;
}

Vector3 FlyingZako::GetLockOnOffset()
{
	return kLockOnOffset;
}

const float FlyingZako::GetAttackInterval() const
{
	return static_cast<float>(s_attackDist(MyRandom::GetInstance().GetRandomEngine()));
}

void FlyingZako::StartFall() const
{
	m_collidable->GetRigid().SetDrag(kFallDrag);
	m_collidable->GetRigid().SetUseGravity(true);
}

void FlyingZako::EndFall() const
{
	m_collidable->GetRigid().SetDragDefault();
	m_collidable->GetRigid().SetUseGravity(false);
}

void FlyingZako::RotateToPlayer()
{
	Enemy::RotateToPlayer(kModelRotateSpeed);
}

void FlyingZako::KeepHeight()
{
	// 地面を探す
	// メッシュの当たり判定を持っているActorを取得
	auto meshes = m_actors.lock()->SearchActor([&](std::shared_ptr<Actor> actor) {return actor->GetCol().GetColKind() == ColKind3D::kPolygon; });
	
	bool isHit = false;

	// なんでこんなところにこんなコード書いてるんだろう
	// 絶対後で同じコード書くよ
	// 地面ポリゴンが自分の下一定範囲に存在するかチェックしている
	for (auto& actor : meshes)
	{
		auto& meshCol = static_cast<MeshCollider&>(actor->GetCol());
		auto colResult = MV1CollCheck_Line(meshCol.GetModelHadle(), meshCol.GetCollisionFrameIndex(), m_pos, m_pos + Vector3::Down() * kFloatHeight);
		
		// 一回でも当たってたら上昇すべき
		isHit |= static_cast<bool>(colResult.HitFlag);
	}

	if (isHit)
	{
		m_collidable->AddVel(Vector3::Up() * TimeScale::GetInstance().GetTimeScale());
	}
	else
	{
		m_collidable->AddVel(Vector3::Down() * TimeScale::GetInstance().GetTimeScale());
	}
}

void FlyingZako::GenerateAtatckCol()
{
	auto col = std::make_shared<FlyingZakoAttackCol>();
	col->Init(std::static_pointer_cast<FlyingZako>(shared_from_this()));
	SpawnActor(col);
}

const Vector3 FlyingZako::GetAttackRigPos() const
{
	return m_model->GetFramePosition(kAttackRigName);
}

DxLib::tagMATRIX FlyingZako::GetAttackRigMat() const
{
	return m_model->GetFrameMatrix(kAttackRigName);
}

const Vector3 FlyingZako::GetAttakDir() const
{
	auto mat = m_model->GetFrameMatrix(kAttackRigName);
	return { mat.m[0][0],mat.m[0][1] ,mat.m[0][2] };
}