#pragma once

#include "MyLibrary/UI/CanvasBehavior.h"

#include <memory>

class Enemy;
class UIController;
class UIBar;
class UIImage;

// ボス専用のHPゲージとか
class BossUI
{
public:

	void Init(std::weak_ptr<Enemy> parent, std::shared_ptr<UIController> ui);
	void Update();

	void Destroy();

private:

	// この組み合わせ頻繁に使ってるしなんかしらの方法でまとめたほうがいいかも
	std::shared_ptr<UIBar> m_hpFill;
	std::shared_ptr<UIBar> m_hpDamage;
	std::shared_ptr<UIImage> m_hpBase;

	std::weak_ptr<Enemy> m_parent;

	int m_changeHPRatioTimer = 0;

};

