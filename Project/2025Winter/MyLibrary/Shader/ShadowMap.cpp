#include "ShadowMap.h"
#include <DxLib.h>

ShadowMap::ShadowMap()
{
}

ShadowMap::~ShadowMap()
{
	// ハンドルを削除
	DeleteShadowMap(m_handle);
}

ShadowMap& ShadowMap::GetInstance()
{
	static ShadowMap instance;
	return instance;
}

void ShadowMap::Init(const Vector3& areaMin, const Vector3& areaMax, const int textureSize, const Vector3& lightDir)
{
	// 変数初期化
	m_areaMin = areaMin;
	m_areaMax = areaMax;
	m_handle = MakeShadowMap(textureSize, textureSize);
	SetShadowMapDrawArea(m_handle, m_areaMin, m_areaMax);
	SetLightDir(lightDir);
}

void ShadowMap::StartShadowMapDraw() const
{
	ShadowMap_DrawSetup(m_handle);
	// 毎フレーム設定しないと影が出ない
	SetUseShadowMap(0, m_handle);
}

void ShadowMap::EndShadowMapDraw() const
{
	ShadowMap_DrawEnd();
}

void ShadowMap::UnsetShadowMap() const
{
	SetUseShadowMap(0, -1);
}

void ShadowMap::SetShadowMapAreaPos(const Vector3& pos)
{
	m_pos = pos;
	SetShadowMapDrawArea(m_handle, m_areaMin + m_pos, m_areaMax + m_pos);
}

void ShadowMap::SetLightDir(const Vector3& dir)
{
	m_lightDir = dir;
	SetShadowMapLightDirection(m_handle, m_lightDir);
}
