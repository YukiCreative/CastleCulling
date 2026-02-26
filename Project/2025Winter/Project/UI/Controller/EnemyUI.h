#pragma once

#include <memory>

class Enemy;
class UIBar;
class UIImage;
class UIController;

// ザコ敵のUI表示をつかさどる
class EnemyUI
{
public:

	// 必要なUIを生成する
	// UIControllerは保持しない
	void Init(std::weak_ptr<Enemy> parent, std::shared_ptr<UIController> ui);
	void Update();

	// 管理してるUI削除
	void Destroy();

private:

	std::shared_ptr<UIBar> m_hpFill;
	std::shared_ptr<UIBar> m_hpDamage;
	std::shared_ptr<UIImage> m_hpBase;

	std::weak_ptr<Enemy> m_parent;

	int m_changeHPRatioTimer = 0;

};

