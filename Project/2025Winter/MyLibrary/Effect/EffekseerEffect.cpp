#include "EffekseerEffect.h"
#include <EffekseerForDXLib.h>

EffekseerEffect::EffekseerEffect() :
	m_handle(-1)
{
}

EffekseerEffect::~EffekseerEffect()
{
	// このインスタンスが死んだとき、エフェクトも死ぬようにする
	Kill();
}

void EffekseerEffect::Init(const int handle, const Vector3& initPos)
{
	m_handle = handle;

	SetPos(initPos);
}

void EffekseerEffect::SetPos(const Vector3& pos)
{
	SetPosPlayingEffekseer3DEffect(m_handle, pos.x, pos.y, pos.z);
}

void EffekseerEffect::SetRotate(const Vector3& rad)
{
	SetRotationPlayingEffekseer3DEffect(m_handle, rad.x, rad.y, rad.z);
}

void EffekseerEffect::SetRotate(const Vector3& axis, const float angle)
{
	auto manager = GetEffekseer3DManager();
	auto eAxis = Effekseer::Vector3D(axis.x, axis.y, axis.z);
	manager->SetRotation(m_handle, eAxis, angle);
}

void EffekseerEffect::SetRotate(const DxLib::tagMATRIX& mat)
{
	auto manager = GetEffekseer3DManager();
	auto effekseerMat = Effekseer::Matrix43();
	// 値のコピー
	for (int i = 0; i < 4; ++i)
	{
		for (int j = 0; j < 3; ++j)
		{
			effekseerMat.Value[i][j] = mat.m[i][j];
		}
	}

	// DxLib行列→エフェクト行列の変換
	// なぜこんなにめんどくさいのか
	// そもそも合っているのか
	auto tempMat = effekseerMat;
	effekseerMat.Value[1][0] = tempMat.Value[2][0];
	effekseerMat.Value[1][1] = tempMat.Value[2][1];
	effekseerMat.Value[1][2] = tempMat.Value[2][2];

	effekseerMat.Value[2][0] = -tempMat.Value[0][0];
	effekseerMat.Value[2][1] = -tempMat.Value[0][1];
	effekseerMat.Value[2][2] = -tempMat.Value[0][2];

	effekseerMat.Value[0][0] = tempMat.Value[1][0];
	effekseerMat.Value[0][1] = tempMat.Value[1][1];
	effekseerMat.Value[0][2] = tempMat.Value[1][2];

	manager->SetMatrix(m_handle, effekseerMat);
}

void EffekseerEffect::SetScale(const Vector3& scale)
{
	SetScalePlayingEffekseer3DEffect(m_handle, scale.x, scale.y, scale.z);
}

void EffekseerEffect::SetPlaySpeed(const float speed)
{
	SetSpeedPlayingEffekseer3DEffect(m_handle, speed);
}

void EffekseerEffect::SendTrigger(const int triggerNum)
{
	auto manager = GetEffekseer3DManager();
	manager->SendTrigger(m_handle, triggerNum);
}

const bool EffekseerEffect::IsPlaying() const
{
	// 再生中 = 0,停止中or再生終了 = -1
	return IsEffekseer3DEffectPlaying(m_handle) == 0;
}

void EffekseerEffect::SetDynamicParam(const float x, const float y, const float z, const float w)
{
	SetDynamicInput3DEffect(m_handle, 0, x);
	SetDynamicInput3DEffect(m_handle, 1, y);
	SetDynamicInput3DEffect(m_handle, 2, z);
	SetDynamicInput3DEffect(m_handle, 3, w);
}

void EffekseerEffect::SetDynamicParamX(const float x)
{
	SetDynamicInput3DEffect(m_handle, 0, x);
}

void EffekseerEffect::SetDynamicParamY(const float y)
{
	SetDynamicInput3DEffect(m_handle, 1, y);
}

void EffekseerEffect::SetDynamicParamZ(const float z)
{
	SetDynamicInput3DEffect(m_handle, 2, z);
}

void EffekseerEffect::SetDynamicParamW(const float w)
{
	SetDynamicInput3DEffect(m_handle, 3, w);
}

void EffekseerEffect::SetColor(const int r, const int g, const int b, const int a)
{
	SetColorPlayingEffekseer3DEffect(m_handle, r, g, b, a);
}

void EffekseerEffect::Kill()
{
	// とりあえず再生を止めればManagerが消してくれる
	// この仕様はのちに都合が悪くて変更するかも
	StopEffekseer3DEffect(m_handle);
}

void EffekseerEffect::SetIsAffectedTimeScale(const bool is)
{
	m_isAffectedTimeScale = is;
}