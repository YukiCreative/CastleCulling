#include "Field.h"
#include "MyLibrary/Model/Model.h"
#include "MyLibrary/Physics/Collidable.h"
#include "MyLibrary/Physics/Collider/MeshCollider.h"
#include "MyLibrary/Physics/NoCollidable.h"
#include "MyLibrary/Physics/Rigid.h"
#include "MyLibrary/Geometry/Geometry.h"

namespace
{
	// この辺はステージの当たり判定においては全部同じなので定数で
	constexpr int kWeight = 0;
	constexpr bool kIsThrough = false;
	constexpr bool kIsStatic = true;

	const Vector2 kDefaultDrag = { 0.0f, 0.0f };
}

Field::Field() :
	Actor(false)
{
}

void Field::Init(const StageObjectStatus& status)
{
	m_name = "Field";

	m_model = std::make_shared<Model>();
	m_model->Init(status.path);

	// 外部からのデータ
	m_pos = status.pos;
	m_model->RotateUpVecX(status.euler.x * Geometry::kDegToRad);
	m_model->RotateUpVecY(status.euler.y * Geometry::kDegToRad);
	m_model->RotateUpVecZ(status.euler.z * Geometry::kDegToRad);

	m_model->SetPos(status.pos);
	m_model->SetScale(status.scale);

	std::shared_ptr<MeshCollider> meshCol = std::make_shared<MeshCollider>();
	bool meshResult = meshCol->Init(m_model, kWeight, kIsThrough, kIsStatic);
	// 当たり判定の初期化に失敗したとき
	if (!meshResult)
	{
		// 当たり判定がないと扱う
		m_collidable = std::make_shared<NoCollidable>();
		return;
	}

	std::shared_ptr<Rigid> rigid = std::make_shared<Rigid>();
	rigid->Init(kDefaultDrag);

	m_collidable = std::make_shared<Collidable>();
	m_collidable->Init(meshCol, rigid);
}

void Field::Update()
{
}

void Field::Draw() const
{
	m_model->Draw();
}

void Field::CommitMove()
{
}