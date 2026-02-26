#include "MeshCollider.h"
#include <DxLib.h>
#include <string>
#include <cassert>
#include "../../Model/Model.h"

namespace
{
	// ポリゴンの当たり判定をさせたいときは必ずこの名前のフレームを用意すること。
	const std::string kCollisionFrameName = "CollisionFrame";
}

MeshCollider::MeshCollider() :
	Collider3D(),
	m_collisionFrameIndex(-2)
{
}

MeshCollider::~MeshCollider()
{
}

bool MeshCollider::Init(std::shared_ptr<Model> model, const int weight, const bool isThrough, const bool isStatic)
{
	Collider3D::Init(model->GetPos(), weight, isThrough, isStatic);
	m_colKind = ColKind3D::kPolygon;
	m_model = model;

	// 当たり判定用のフレームを確認、記憶しておく
	m_collisionFrameIndex = MV1SearchFrame(m_model->m_handle, kCollisionFrameName.c_str());
	// フレームがなかった時、失敗するけどエラーを吐かずに失敗したと伝える
	if (m_collisionFrameIndex == -2)
	{
		return false;
	}

	// 当たり判定の準備
	const int setUp = MV1SetupCollInfo(m_model->m_handle, m_collisionFrameIndex, 8, 8, 8);
	assert(setUp != -1 && "コリジョン情報の初期化に失敗した");

	// 当たり判定のためのメッシュは描画しない
	MV1SetFrameVisible(m_model->m_handle, m_collisionFrameIndex, false);

	return true;
}

void MeshCollider::Draw() const
{
	// 見えないフレームを見えるようにしてワイヤーで描画
	MV1SetWireFrameDrawFlag(m_model->m_handle, false);
	MV1SetFrameVisible(m_model->m_handle, m_collisionFrameIndex, true);
	MV1SetMeshBackCulling(m_model->m_handle, m_collisionFrameIndex, false);
	MV1DrawFrame(m_model->m_handle, m_collisionFrameIndex);
	// 元に戻す
	MV1SetFrameVisible(m_model->m_handle, m_collisionFrameIndex, false);
	MV1SetMeshBackCulling(m_model->m_handle, m_collisionFrameIndex, true);
	MV1SetWireFrameDrawFlag(m_model->m_handle, false);
}

void MeshCollider::UpdateCol() const
{
	MV1RefreshCollInfo(m_model->m_handle, m_collisionFrameIndex);
}

int MeshCollider::GetModelHadle() const
{
	return m_model->m_handle;
}

int MeshCollider::GetCollisionFrameIndex() const
{
	return m_collisionFrameIndex;
}
