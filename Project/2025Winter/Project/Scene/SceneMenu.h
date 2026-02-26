#pragma once
#include "MyLibrary/Scene/Scene.h"

class SceneMenu : public Scene
{
public:
	SceneMenu();
	~SceneMenu();

	void Init() override;
	void Update() override;
	void Draw() const override;

	void Entry() override;
	void Leave() override;

private:
};

