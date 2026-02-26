#include "EventScenePlayer.h"

#include "MyLibrary/Model/AnimationModel.h"
#include "MyLibrary/Model/Model.h"
#include "MyLibrary/Geometry/Vector2.h"
#include "MyLibrary/Geometry/Geometry.h"
#include "MyLibrary/Physics/Collider/CapsuleCollider.h"
#include "MyLibrary/Physics/Rigid.h"
#include "MyLibrary/Physics/Collidable.h"

namespace
{
	const std::string kModelName = "Player";
	const std::string kSwordModelName = "greatsword";
	constexpr float kAnimSpeed = 30.0f;

	const Vector3 kCapsuleStartPosOffset = { 0.0f, 60.0f, 0.0f };
	const Vector3 kCapsuleEndPosOffset = { 0.0f, 180.0f, 0.0f };
	const Vector3 kDodgeColOffset = { 0.0f, 120.0f, 0.0f };
	constexpr int kWeight = 10;
	constexpr bool  kIsThrough = false;
	constexpr bool  kIsStatic = false;
	constexpr float kRadius = 60.0f;

	const Vector2 kDefaultDrag = { 0.15f, 0.01f };
	constexpr float kMoveThreshold = 0.01f;
	constexpr float kRunThreshold = 0.4f;

	const Vector3 kTargetPosOffset = { 0.0f, 200.0f, 0.0f };

	const std::string kSwordRigName = "mixamorig:RightWeaponRig";

	const MATRIX kPosOffsetMat = MGetTranslate({ 0.0f, -20.0f, 0.0f });

	const std::string kInitAnimName = "Armature|StandUp";
	const std::string kDefaultAnimName = "Armature|Idle";
}

EventScenePlayer::EventScenePlayer() :
	Actor(false)
{
}

void EventScenePlayer::Init()
{
	m_pos = { 0.0f, 0.0f, 0.0f };

	// イベントシーン用のタグを付ける
	m_name = "Player";

	m_kind = ActorKind::kPlayer;

	m_model = std::make_shared<AnimationModel>();
	m_model->Init(kModelName, kAnimSpeed);

	// プレイヤーの向き変える
	m_model->RotateUpVecY(Geometry::kPi);
	// アニメーション
	m_model->ChangeAnimation(kInitAnimName, false);

	// モデルだけの剣を生成
	m_sword = std::make_shared<Model>();
	m_sword->Init(kSwordModelName);

	auto col = std::make_shared<CapsuleCollider>();
	col->Init(m_pos + kCapsuleStartPosOffset, m_pos + kCapsuleEndPosOffset, kWeight, kIsThrough, kIsStatic, kRadius);

	auto rigid = std::make_shared<Rigid>();
	rigid->Init(kDefaultDrag);

	m_collidable = std::make_shared<Collidable>();
	m_collidable->Init(col, rigid);
}

void EventScenePlayer::Update()
{
	// アニメーションが終わり、デフォルトアニメーションを流す設定になっていれば
	if (m_model->IsEnd() && m_isPlayDafaultAnimation)
	{
		// デフォルトアニメーションをループ
		m_model->ChangeAnimation(m_defaultAnimationName, true);
	}
	m_model->Update();
}

void EventScenePlayer::Draw() const
{
	m_sword->Draw();
	m_model->Draw();
}

void EventScenePlayer::CommitMove()
{
	m_pos += m_collidable->UpdateRigid();
	m_model->SetPos(m_pos);

	m_sword->SetMatrix(MMult(kPosOffsetMat, m_model->GetFrameMatrix(kSwordRigName)));
	auto pos = m_sword->GetPos();
}

void EventScenePlayer::ChangeAnimation(const std::string& animName, const bool isLoop)
{
	m_model->ChangeAnimation(animName, isLoop);
}
