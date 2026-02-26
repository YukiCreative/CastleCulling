#include "PostEffectVignette.h"

#include "MyLibrary/Shader/ShaderDraw.h"

#include <DxLib.h>
#include <string>

namespace
{
	const std::string kPSPath = "Data/Shader/Vignette.pso";
}

PostEffectVignette::~PostEffectVignette()
{
	DeleteShader(m_psH);
	DeleteShaderConstantBuffer(m_cBuffH);
}

void PostEffectVignette::Init()
{
	// ピクセルシェーダー読み込み
	m_psH = LoadPixelShader(kPSPath.c_str());

	// 定数バッファ準備
	m_cBuffH = CreateShaderConstantBuffer(sizeof(CBuffer));
	m_cBuff = static_cast<CBuffer*>(GetBufferShaderConstantBuffer(m_cBuffH));
}

void PostEffectVignette::Update()
{
	// 更新
	UpdateShaderConstantBuffer(m_cBuffH);
}

void PostEffectVignette::Draw(const int rt) const
{
	SetShaderConstantBuffer(m_cBuffH, DX_SHADERTYPE_PIXEL, 4);

	SetDrawBlendMode(DX_BLENDMODE_ALPHA, 255);
	ShaderDraw::DrawScreen(rt, m_psH);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

void PostEffectVignette::SetColor(const Vector3& color)
{
	m_cBuff->color = color;
}

void PostEffectVignette::SetSize(const float size)
{
	m_cBuff->size = size;
}
