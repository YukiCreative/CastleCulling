#include "Button.h"
#include "UIController.h"
#include "Image.h"
#include "MyLibrary/Shader/ShaderDraw.h"
#include "Project/CSV/UIStatus.h"
#include <cassert>

namespace
{
	constexpr float kSelectBright = 1.0f;
	constexpr float kDiselectBright = 0.5f;
	// 255に掛けたら1になる係数
	constexpr float kAlphaMult = 0.00392156f;
}

Button::Button()
{
}

void Button::Init(std::shared_ptr<UIStatus> data, std::function<void()> event)
{
	m_data = data;
	m_pressEvent = event;

	m_image = std::make_shared<Image>();
	m_image->Init(m_data->imgName);
	m_image->SetScale(m_data->scale);

	// 遷移先初期化
	SelectableUI::Init();

	// 不透明に
	m_image->SetImageBlendParam(255.0f);
}

void Button::Draw() const
{
	// 定数バッファの透明度を更新
	if (m_image->GetBlendParam() > 0.0f)
	{
		m_cBuff->alpha = m_image->GetBlendParam() / 255;
	}
	else
	{
		m_cBuff->alpha = 0.0f;
	}
	UpdateShaderConstantBuffer(m_cBuffH);

	// 定数バッファを準備
	SetShaderConstantBuffer(m_cBuffH, DX_SHADERTYPE_PIXEL, 4);

	const Vector2 imgSize = m_image->GetImageScaleSize();

	SetDrawBlendMode(DX_BLENDMODE_ALPHA, 255);
	ShaderDraw::ShaderDrawGraph(m_data->pos - imgSize * 0.5f, m_data->pos + imgSize * 0.5f, m_image->GetHandle(), s_highLightPSH);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, -1);
}

void Button::OnPress()
{
	m_pressEvent();
}

void Button::OnSelect()
{
	// 画像を明るくする(元に戻す)
	m_cBuff->bright = kSelectBright;
	UpdateShaderConstantBuffer(m_cBuffH);
}

void Button::OnDiselect()
{
	// 画像を暗くする
	m_cBuff->bright = kDiselectBright;
	UpdateShaderConstantBuffer(m_cBuffH);
}

void Button::SelectUpdate()
{
	// アニメーション
	// ここに書くとライブラリ共通になってしまうけどしょうがない(Unityも似たようなもんだし)

	// TODO:なんか選択してることが分かるような表現
}

void Button::DiselectUpdate()
{
}

void Button::Commit()
{
	m_image->SetScale(m_data->scale);
}
