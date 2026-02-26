#include "Model.h"

#include "MyLibrary/Geometry/Geometry.h"

#include "ModelStore.h"

#include <cassert>
#include <DxLib.h>

Model::Model() :
	m_handle(-1)
{
}

Model::~Model()
{
	MV1DeleteModel(m_handle);
}

void Model::Init(const int duplicateHandle)
{
	m_handle = MV1DuplicateModel(duplicateHandle);
}

void Model::Init(const std::string& path)
{
	// ModelStoreÇ…ì«Ç›çûÇ‹ÇÍÇƒÇ¢ÇÍÇŒÇªÇÍÇï°êª
	// ÇªÇ§Ç≈Ç»Ç≠ÇƒÇ‡StoreÇ…í«â¡ÇµÇΩÇ§Ç¶Ç≈ÇªÇÍÇï°êª

	auto& modelStore = ModelStore::GetInstance();

	modelStore.AddModel(path);

	m_handle = modelStore.DupilicateHandle(path);
}

void Model::SetPos(const Vector3& pos) const
{
	MV1SetPosition(m_handle, pos);
}

const Vector3 Model::GetPos() const
{
	return MV1GetPosition(m_handle);
}

void Model::Draw() const
{
	MV1DrawModel(m_handle);
}

void Model::RotateUpVecX(const float rad)
{
	const Vector3 nowRotate = MV1GetRotationXYZ(m_handle);
	MV1SetRotationXYZ(m_handle, nowRotate + Vector3{ rad, 0, 0 });
}

void Model::RotateUpVecY(const float rad)
{
	const Vector3 nowRotate = MV1GetRotationXYZ(m_handle);
	MV1SetRotationXYZ(m_handle, nowRotate + Vector3{0, rad, 0});
}

void Model::RotateUpVecZ(const float rad)
{
	const Vector3 nowRotate = MV1GetRotationXYZ(m_handle);
	MV1SetRotationXYZ(m_handle, nowRotate + Vector3{ 0, 0, rad });
}

void Model::SetRotateXYZ(const Vector3& euler)
{
	MV1SetRotationXYZ(m_handle, euler * Geometry::kDegToRad);
}

void Model::SetMatrix(DxLib::tagMATRIX mat)
{
	MV1SetMatrix(m_handle, mat);
}

void Model::SetScale(const Vector3& scale)
{
	MV1SetScale(m_handle, scale);
}

DxLib::tagMATRIX Model::GetMatrix() const
{
	return MV1GetMatrix(m_handle);
}

DxLib::tagMATRIX Model::GetFrameMatrix(const std::string frameName) const
{
	return MV1GetFrameLocalWorldMatrix(m_handle, MV1SearchFrame(m_handle, frameName.c_str()));
}

Vector3 Model::GetFramePosition(const std::string& frameName) const
{
	return MV1GetFramePosition(m_handle, MV1SearchFrame(m_handle, frameName.c_str()));
}

Vector3 Model::GetFramePosition(const int frameIndex) const
{
	return MV1GetFramePosition(m_handle, frameIndex);
}

const int Model::GetFrameNum() const
{
	return MV1GetFrameNum(m_handle);
}

const Vector3 Model::GetModelBBMin() const
{
	const int frameNum = GetFrameNum();
	Vector3 minPos = MV1GetFrameMinVertexLocalPosition(m_handle, 0);
	for (int i = 1; i < frameNum; ++i)
	{
		const Vector3 frameMinPos = MV1GetFrameMinVertexLocalPosition(m_handle, i);
		minPos.x = std::min(minPos.x, frameMinPos.x);
		minPos.y = std::min(minPos.y, frameMinPos.y);
		minPos.z = std::min(minPos.z, frameMinPos.z);
	}
	return minPos;
}

const Vector3 Model::GetModelBBMax() const
{
	const int frameNum = GetFrameNum();
	Vector3 maxPos = MV1GetFrameMaxVertexLocalPosition(m_handle, 0);
	for (int i = 1; i < frameNum; ++i)
	{
		const Vector3 frameMaxPos = MV1GetFrameMaxVertexLocalPosition(m_handle, i);
		maxPos.x = std::max(maxPos.x, frameMaxPos.x);
		maxPos.y = std::max(maxPos.y, frameMaxPos.y);
		maxPos.z = std::max(maxPos.z, frameMaxPos.z);
	}
	return maxPos;
}

void Model::SetWriteZBuffer(const bool writeOrNot)
{
	MV1SetUseZBuffer(m_handle, writeOrNot);
	MV1SetWriteZBuffer(m_handle, writeOrNot);
}

void Model::SetVisibility(const int frameIndex, const bool visibleOrNot)
{
	MV1SetFrameVisible(m_handle, frameIndex, visibleOrNot);
}

void Model::SetVisibility(const std::string& frameName, const bool visibleOrNot)
{
	MV1SetFrameVisible(m_handle, MV1SearchFrame(m_handle, frameName.c_str()), visibleOrNot);
}

std::string Model::GetVertexType() const
{
	switch (MV1GetTriangleListVertexType(m_handle, 0))
	{
	case DX_MV1_VERTEX_TYPE_1FRAME:
		return "1Frame";
	case DX_MV1_VERTEX_TYPE_4FRAME:
		return "4Frame";
	case DX_MV1_VERTEX_TYPE_8FRAME:
		return "8Frame";
	case DX_MV1_VERTEX_TYPE_FREE_FRAME:
		return "FreeFrame";
	case DX_MV1_VERTEX_TYPE_NMAP_1FRAME:
		return "Normal1Frame";
	case DX_MV1_VERTEX_TYPE_NMAP_4FRAME:
		return "Normal4Frame";
	case DX_MV1_VERTEX_TYPE_NMAP_8FRAME:
		return "Normal8Frame";
	case DX_MV1_VERTEX_TYPE_NMAP_FREE_FRAME:
		return "NormalFreeFrame";
	default:
		return "?";
	}
}
