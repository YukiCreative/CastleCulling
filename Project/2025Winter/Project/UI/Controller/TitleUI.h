#pragma once
#include <memory>
#include <array>

class Player;
class UIBar;
class UIImage;
class UIController;
class Button;
class Image;

// タイトルのUI処理
class TitleUI
{
public:

	void Init(std::weak_ptr<UIController> controller);

	// UIに情報をセット
	void UpdateUIParam();

private:

	// UIを管理している元
	std::weak_ptr<UIController> m_uiController;
	// タイトルロゴ
	std::shared_ptr<UIImage> m_title;
	// Start
	std::shared_ptr<Button> m_startButton;
	// Exit
	std::shared_ptr<Button> m_exitButton;

	std::array<std::shared_ptr<Image>, 3> m_images;

	// 最初の2秒はUI非表示
	float m_tick = -240.0f;
};

