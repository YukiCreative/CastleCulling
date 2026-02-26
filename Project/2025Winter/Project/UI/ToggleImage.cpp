#include "ToggleImage.h"

#include "MyLibrary/UI/Image.h"

#include "Project/CSV/UIStatus.h"

namespace
{
	// offの時の画像は、dataのファイル名の先頭にこれを付けているきまり
	const std::string kToggleOffImageName = "Off_";
	// Onのファイル名
	const std::string kToggleOnImageName = "On_";
}

ToggleImage::ToggleImage()
{
}

void ToggleImage::Init(std::shared_ptr<UIStatus> data)
{
	m_data = data;

	// 画像
	m_img = std::make_shared<Image>();
	m_img->Init(kToggleOffImageName + data->imgName);
	m_img->SetScale(m_data->scale);
}

void ToggleImage::Update()
{
}

void ToggleImage::Draw() const
{
	m_img->Draw(m_data->pos);
}

void ToggleImage::Toggle()
{
	// 画像切り替えるだけ

	m_img->SetGraph((m_isOn ? kToggleOffImageName : kToggleOnImageName) + m_data->imgName);
	m_isOn = !m_isOn;
}

void ToggleImage::Commit()
{
	// スケール反映
	m_img->SetScale(m_data->scale);
}
