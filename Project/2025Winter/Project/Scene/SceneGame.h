#pragma once
#include "MyLibrary/Scene/Scene.h"

class StageManager;
class SkyBox;
class PlayerUI;
class Player;

class SceneGame : public Scene
{
public:
	SceneGame();
	~SceneGame();

	void Init() override;
	void Update() override;
	void Draw() const override;

	void Entry() override;
	void Leave() override;

private:

	std::shared_ptr<StageManager> m_stage;

	std::shared_ptr<SkyBox>  m_skyBox;

	std::shared_ptr<PlayerUI> m_playerUI;

	//ポストエフェクトを消すために保持
	std::weak_ptr<Player> m_player;

private:

	// デバッグ処理を分けた
	void DebugUpdate();
};

