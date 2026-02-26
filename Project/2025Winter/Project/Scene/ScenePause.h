#pragma once
#include "MyLibrary/Scene/Scene.h"

class Image;

class ScenePause : public Scene
{
public:
	ScenePause();
	~ScenePause();

	void Init() override;
	void Update() override;
	void Draw() const override;

	void Entry() override;
	void Leave() override;

private:

	// シェーダ関連のハンドルもクラス化したほうがいいかも
	struct CBuff
	{
		float time;
		float dammy[3];
	};

	int m_dissolveTex;
	int m_psH;
	int m_cBuffH;
	CBuff* m_cBuff;
	int m_renderTarget;
	
	// シーン遷移制御

	// ポーズ画面を継続するかどうか
	bool m_isPause;
};

