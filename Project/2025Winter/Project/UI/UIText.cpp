#include "UIText.h"

#include "Project/CSV/UIStatus.h"
#include <DxLib.h>

UIText::~UIText()
{
	// ハンドルを削除
	DeleteFontToHandle(m_fontH);
}

void UIText::Init(std::shared_ptr<UIStatus> data)
{
	m_data = data;

	// フォントハンドルを作成
	m_fontH = CreateFontToHandle(m_data->imgName.c_str(), static_cast<int>(m_data->scale), 0);
}

void UIText::Update()
{
}

void UIText::Draw() const
{
	// フォントハンドルから描画
	DrawStringToHandle(static_cast<int>(m_data->pos.x), static_cast<int>(m_data->pos.y), m_data->imgName.c_str(), m_color, m_fontH);
}

void UIText::Commit()
{
}
