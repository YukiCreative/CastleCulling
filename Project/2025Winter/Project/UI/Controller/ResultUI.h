#pragma once
#include <memory>
#include <array>

class Player;
class UIBar;
class UIImage;
class UIController;

// リザルトのUIの処理を他クラスに分けただけ
class ResultUI
{
public:

	void Init(std::weak_ptr<UIController> controller, const int clearTime);

	// UIに情報をセット
	void UpdateUIParam();

private:

	// UIを管理している元
	std::weak_ptr<UIController> m_uiController;
	// リザルト画像
	// クリアタイム画像
	// クリアタイム数字
	// 画像を切り替える
	std::array<std::shared_ptr<UIImage>, 2> m_clearTimeMinutes;
	std::array<std::shared_ptr<UIImage>, 2> m_clearTimeSecond;
	// タイトルへ戻る
};

