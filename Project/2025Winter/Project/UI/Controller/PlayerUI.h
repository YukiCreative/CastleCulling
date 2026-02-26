#pragma once
#include <memory>

class Player;
class UIBar;
class UIImage;
class UIController;

// プレイヤーの情報を取得してUIに横流しするやつ
class PlayerUI
{
public:

	void Init(std::shared_ptr<Player> player, std::weak_ptr<UIController> uiController);

	// UIに情報をセット
	void UpdateUIParam();

private:

	// バーを分けたからクラスが多くなった

	// プレイヤーの参照
	std::shared_ptr<Player> m_player;
	// HPバーの参照
	std::shared_ptr<UIBar> m_hpBar;
	// 減少表現用
	std::shared_ptr<UIBar> m_hpBarDamage;
	// 回復表現用
	std::shared_ptr<UIBar> m_hpBarHeal;
	// 必殺技ゲージの参照
	std::shared_ptr<UIBar> m_spBar;
	// 減少表現用
	std::shared_ptr<UIBar> m_spBarDamage;
	// ロックオンのカーソル
	std::shared_ptr<UIImage> m_lockOnCursor;
	// 必殺技が撃てますよ
	std::shared_ptr<UIImage> m_specialAttackGuide;
	// 必殺技ゲージの主張
	std::shared_ptr<UIBar> m_specialHighlight;

	// 最後にHPが変化して何フレーム経ったか
	int m_changeHPRatioTimer = 0;
	// 最後にSPが変化して何フレーム経ったか
	int m_changeSPRatioTimer = 0;
	// HP回復中...
	bool m_isHealing = false;
	// HP回復演出の輝度
	float m_alphaTimer = 0.0f;
	float m_specialGuideTimer = 0.0f;
};

