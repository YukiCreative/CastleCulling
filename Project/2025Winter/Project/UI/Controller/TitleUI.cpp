#include "TitleUI.h"

#include "MyLibrary/UI/UIController.h"
#include "MyLibrary/UI/Image.h"
#include "MyLibrary/UI/Button.h"
#include "MyLibrary/Time/TimeScale.h"

#include "Project/UI/UIImage.h"

namespace
{
	constexpr float kTickSpeed = 2.0f;
}

void TitleUI::Init(std::weak_ptr<UIController> controller)
{
	m_uiController = controller;
	m_title = std::static_pointer_cast<UIImage>(m_uiController.lock()->GetUI("Title"));
	m_startButton = std::static_pointer_cast<Button>(m_uiController.lock()->GetUI("Start"));
	m_exitButton = std::static_pointer_cast<Button>(m_uiController.lock()->GetUI("Exit"));

	// ‰æ‘œŽæ“¾
	m_images[0] = m_title->GetImage();
	m_images[1] = m_startButton->GetImage();
	m_images[2] = m_exitButton->GetImage();

	for (auto& image : m_images)
	{
		image->SetImageBlendMode(DX_BLENDMODE_ALPHA);
	}
}

void TitleUI::UpdateUIParam()
{
	m_tick += TimeScale::GetInstance().GetTimeScale() * kTickSpeed;

	// Å‰“§–¾A‚¾‚ñ‚¾‚ñ•s“§–¾
	for (auto& image : m_images)
	{
		image->SetImageBlendParam(m_tick);
	}
}