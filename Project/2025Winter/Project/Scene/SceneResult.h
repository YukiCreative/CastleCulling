#pragma once
#include "MyLibrary/Scene/Scene.h"

class ResultUI;

class SceneResult : public Scene
{
public:
	SceneResult();

	void Init() override;
	void Update() override;
	void Draw() const override;

	void Entry() override;
	void Leave() override;

private:

	// datÇ©ÇÁì«Ç›çûÇﬁ
	int m_clearTime = 0;

	std::shared_ptr<ResultUI> m_resultUI;

private:

	void LoadClearTime();
};

