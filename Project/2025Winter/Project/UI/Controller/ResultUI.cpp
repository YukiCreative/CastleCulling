#include "ResultUI.h"

#include "MyLibrary/UI/UIController.h"

#include "Project/UI/UIImage.h"

namespace
{
	const std::string kNumberImageBaseName = "Number_";
	const std::string kNumberImageExtention = ".png";
}

void ResultUI::Init(std::weak_ptr<UIController> controller, const int clearTime)
{
	m_uiController = controller;

	// それぞれのUIの参照をもらう
	m_clearTimeMinutes[0] = std::static_pointer_cast<UIImage>(m_uiController.lock()->GetUI("ClearTimeMinutes1"));
	m_clearTimeMinutes[1] = std::static_pointer_cast<UIImage>(m_uiController.lock()->GetUI("ClearTimeMinutes2"));
	m_clearTimeSecond[0] = std::static_pointer_cast<UIImage>(m_uiController.lock()->GetUI("ClearTimeSecond1"));
	m_clearTimeSecond[1] = std::static_pointer_cast<UIImage>(m_uiController.lock()->GetUI("ClearTimeSecond2"));

	// クリアタイムを設定
	// フレームを分表記にする
	int totalSecond = clearTime / 60;
	int minutes = totalSecond / 60;
	int minutesSecondDigit = minutes / 10;
	int minutesFirstDigit = minutes % 10;
	int second = totalSecond - minutes * 60;
	int secondSecondDigit = second / 10;
	int secondFirstDigit = second % 10;
	// 桁ごとに数字にあった画像を設定
	m_clearTimeMinutes[0]->SetGraph(kNumberImageBaseName + std::to_string(minutesSecondDigit) + kNumberImageExtention);
	m_clearTimeMinutes[1]->SetGraph(kNumberImageBaseName + std::to_string(minutesFirstDigit) + kNumberImageExtention);
	m_clearTimeSecond[0]->SetGraph(kNumberImageBaseName + std::to_string(secondSecondDigit) + kNumberImageExtention);
	m_clearTimeSecond[1]->SetGraph(kNumberImageBaseName + std::to_string(secondFirstDigit) + kNumberImageExtention);
}

void ResultUI::UpdateUIParam()
{
	// TODO:アニメーションとかしたい
	// 画面を動かしたい
}