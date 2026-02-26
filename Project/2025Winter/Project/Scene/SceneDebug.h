#pragma once
#include "MyLibrary/Scene/Scene.h"

class SceneDebug : public Scene
{
public:

	void Init() override;
	void Update() override;
	void Draw() const override;

	void Entry() override;
	void Leave() override;

private:
};

