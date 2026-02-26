#include "SkyBox.h"

#include "MyLibrary/Camera/Camera.h"
#include "MyLibrary/Camera/CameraController.h"
#include "MyLibrary/Model/Model.h"
#include "MyLibrary/Shader/ShaderDraw.h"
#include "MyLibrary/UI/ImageStore.h"
#include "MyLibrary/Physics/NoCollidable.h"

#include <cassert>
#include <DxLib.h>

namespace
{
	const std::string kPixcelShaderPath = "Data/Shader/SkyBox.pso";
}

SkyBox::~SkyBox()
{
	// いろいろリソース開放
	DeleteShader(m_psH);
	DeleteGraph(m_imgH);
	DeleteShaderConstantBuffer(m_cbuffH);
}

void SkyBox::Init(const std::string& texturePath)
{
	// テクスチャ読み込み
	m_imgH = LoadGraph(texturePath.c_str());
	// シェーダ読み込み
	m_psH = LoadPixelShader(kPixcelShaderPath.c_str());
	// 定数バッファ作成
	m_cbuffH = CreateShaderConstantBuffer(sizeof(CBuffer));
	// 定数バッファ同期
	m_cBuff = static_cast<CBuffer*>(GetBufferShaderConstantBuffer(m_cbuffH));
}

void SkyBox::Update()
{
	// 今のレンダーターゲットに今のカメラのパラメータが反映されてなかったので設定する
	// ここじゃなくてもっとふさわしい位置で更新すべきかも
	CameraController::GetInstance().GetCurrentCamera()->Commit();

	// 定数バッファ更新

	// ビュー行列の平行移動を削除
	auto viewInverse = MGetRotElem(GetCameraViewMatrix());
	// 反転術式
	viewInverse = MInverse(viewInverse);
	// 射影
	auto projInverse = MInverse(GetCameraProjectionMatrix());

	// この関数は左から順に行列が適用される
	auto mat = MMult(projInverse, viewInverse);

	m_cBuff->cameraDirMat = mat;
	UpdateShaderConstantBuffer(m_cbuffH);
}

void SkyBox::Draw() const
{
	// 定数バッファ送る
	SetShaderConstantBuffer(m_cbuffH, DX_SHADERTYPE_PIXEL, 4);

	// 描画
	ShaderDraw::DrawScreen(m_imgH, m_psH);
}