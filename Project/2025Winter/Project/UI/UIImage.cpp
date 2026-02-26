#include "UIImage.h"

#include "MyLibrary/UI/Image.h"
#include "ToggleImage.h"

#include "Project/CSV/UIStatus.h"

UIImage::UIImage()
{
}

void UIImage::Init(std::shared_ptr<UIStatus> data)
{
	m_data = data;
	m_image = std::make_shared<Image>();
	m_image->Init(data->imgName);
	m_image->SetScale(data->scale);
}

void UIImage::Init(const std::string& uiName, const std::string& imgName)
{
	// dataインスタンスを設定しないと動かないので作る
	m_data = std::make_shared<UIStatus>();
	m_data->imgName = imgName;
	m_data->kind = "Image";
	m_data->name = uiName;

	m_image = std::make_shared<Image>();
	m_image->Init(m_data->imgName);
	m_image->SetScale(m_data->scale);
}

void UIImage::Update()
{
}

void UIImage::Draw() const
{
	m_image->Draw(m_data->pos);
}

void UIImage::SetGraph(const std::string& imgName)
{
	m_image->SetGraph(imgName);
}

void UIImage::Commit()
{
	m_image->SetScale(m_data->scale);
}
