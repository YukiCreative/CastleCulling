#include "StageTrigger.h"

#include "MyLibrary/Physics/Collidable.h"
#include "MyLibrary/Physics/Collider/MeshCollider.h"
#include "MyLibrary/Physics/Rigid.h"
#include "MyLibrary/Model/Model.h"
#include "MyLibrary/Geometry/Geometry.h"

#include "Project/CSV/StageTriggerData.h"

#include <string>
#include <DxLib.h>
#include <cassert>

namespace
{
	const std::string kCubeModelPath = "Cube";
}

StageTrigger::StageTrigger() :
	Actor(false)
{
}

void StageTrigger::Init(std::unordered_map<std::string, std::function<void()>> events, const StageTriggerData& status)
{
	// ポリゴンで当たり判定する

	m_model = std::make_shared<Model>();
	m_model->Init(kCubeModelPath);

	// イベント設定
	assert(events.contains(status.eventName) && "イベントが存在しない");
	m_event = events[status.eventName];

	// 外部からのデータ
	m_pos = status.pos;
	m_model->RotateUpVecX(status.rotate.x * Geometry::kDegToRad);
	m_model->RotateUpVecY(status.rotate.y * Geometry::kDegToRad);
	m_model->RotateUpVecZ(status.rotate.z * Geometry::kDegToRad);

	m_model->SetScale(status.scale);

	m_model->SetPos(m_pos);

	// モデルの位置を設定してから当たり判定
	auto col = std::make_shared<MeshCollider>();
	col->Init(m_model, 0, true, false);

	auto rigid = std::make_shared<Rigid>();
	rigid->Init({ 0.0f, 0.0f });

	m_collidable = std::make_shared<Collidable>();
	m_collidable->Init(col, rigid);
}

void StageTrigger::Update()
{
	// なし
}

void StageTrigger::Draw() const
{
	// 見えない

#if _DEBUG
	if (CheckHitKey(KEY_INPUT_C))
	m_model->Draw();
#endif 
}

void StageTrigger::OnCollisionEnter(std::shared_ptr<Actor> other)
{
	// プレイヤーと当たったら
	// イベント実行
	if (other->GetKind() == ActorKind::kPlayer)
	{
		m_event();
		// 自分を削除
		Destroy();
		return;
	}
}

void StageTrigger::OnCollisionStay(std::shared_ptr<Actor> other)
{
	// プレイヤーと当たったら
	// イベント実行
	if (other->GetKind() == ActorKind::kPlayer)
	{
		m_event();
		// 自分を削除
		Destroy();
		return;
	}
}

void StageTrigger::CommitMove()
{
}
