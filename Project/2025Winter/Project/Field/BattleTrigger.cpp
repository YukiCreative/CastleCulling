#include "BattleTrigger.h"

#include "MyLibrary/Physics/Collidable.h"
#include "MyLibrary/Physics/Collider/MeshCollider.h"
#include "MyLibrary/Physics/Rigid.h"
#include "MyLibrary/Model/Model.h"
#include "MyLibrary/Geometry/Geometry.h"

#include "Project/GameManagement/BattleManager.h"

#include <DxLib.h>

namespace
{
	const std::string kCubeModelPath = "Cube";
}

BattleTrigger::BattleTrigger() :
	Actor(false)
{
}

void BattleTrigger::Init(const int battleNum, const Transform& status, std::weak_ptr<BattleManager> battle)
{
	m_battleNum = battleNum;
	// ポリゴンで当たり判定する

	m_model = std::make_shared<Model>();
	m_model->Init(kCubeModelPath);

	// 外部からのデータ
	m_pos = status.pos;
	m_model->RotateUpVecX(status.euler.x * Geometry::kDegToRad);
	m_model->RotateUpVecY(status.euler.y * Geometry::kDegToRad);
	m_model->RotateUpVecZ(status.euler.z * Geometry::kDegToRad);

	m_model->SetScale(status.scale);

	m_model->SetPos(m_pos);

	// イベントの送り先を記憶
	m_battleManager = battle;

	// モデルの位置を設定してから当たり判定
	auto col = std::make_shared<MeshCollider>();
	col->Init(m_model, 0, true, false);

	auto rigid = std::make_shared<Rigid>();
	rigid->Init({ 0.0f, 0.0f });

	m_collidable = std::make_shared<Collidable>();
	m_collidable->Init(col, rigid);
}

void BattleTrigger::Update()
{
}

void BattleTrigger::Draw() const
{
#if _DEBUG
	if (CheckHitKey(KEY_INPUT_C))
		m_model->Draw();
#endif 
}

void BattleTrigger::OnCollisionEnter(std::shared_ptr<Actor> other)
{
	// プレイヤーと当たったら
	// 戦闘イベント開始
	if (other->GetKind() == ActorKind::kPlayer)
	{
		m_battleManager.lock()->Battle(m_battleNum);
		Destroy();
		return;
	}
}

void BattleTrigger::CommitMove()
{
}
