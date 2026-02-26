#include "BattleWall.h"

#include "MyLibrary/Model/Model.h"
#include "MyLibrary/Physics/Collidable.h"
#include "MyLibrary/Physics/Collider/MeshCollider.h"
#include "MyLibrary/Physics/Rigid.h"
#include "MyLibrary/Geometry/Geometry.h"
#include "MyLibrary/Effect/EffectManager.h"
#include "MyLibrary/Effect/EffekseerEffect.h"

#include "Project/CSV/BattleObjectStatus.h"

namespace
{
	// この辺はステージの当たり判定においては全部同じなので定数で
	constexpr int kWeight = 0;
	constexpr bool kIsThrough = false;
	constexpr bool kIsStatic = true;

	const Vector2 kDefaultDrag = { 0.0f, 0.0f };

	const std::string kWallEffectName = "BattleWall.efkefc";

	const std::string kCubeModelPath = "Cube";
}

BattleWall::BattleWall() :
	Actor(false)
{
}

void BattleWall::Init(const BattleObjectStatus& status)
{
	m_name = "BattleWall";

	// キューブで壁作る
	m_model = std::make_shared<Model>();
	m_model->Init(kCubeModelPath);

	// 外部からのデータ
	m_pos = status.pos;
	m_model->SetRotateXYZ(status.euler);

	m_model->SetScale(status.scale);

	m_model->SetPos(m_pos);

	// モデルの位置を設定してから当たり判定
	auto col = std::make_shared<MeshCollider>();
	col->Init(m_model, kWeight, kIsThrough, kIsStatic);

	auto rigid = std::make_shared<Rigid>();
	rigid->Init({ 0.0f, 0.0f });

	m_collidable = std::make_shared<Collidable>();
	m_collidable->Init(col, rigid);

	// エフェクト生成
	m_wallEffect = EffectManager::GetInstance().GenerateEffect(kWallEffectName, m_pos);
	// 第一、第二引数がスケール、第三引数がY軸回転(ラジアン)
	m_wallEffect.lock()->SetDynamicParam(status.scale.x, status.scale.y, status.euler.y * Geometry::kDegToRad, 0.0f);
}

void BattleWall::Update()
{
	// 出現処理
	

	// 消滅処理
}

void BattleWall::Draw() const
{
	m_model->Draw();
}

void BattleWall::CommitMove()
{
}

void BattleWall::DeleteWall()
{
	// 削除トリガー
	m_wallEffect.lock()->SendTrigger(0);
}
