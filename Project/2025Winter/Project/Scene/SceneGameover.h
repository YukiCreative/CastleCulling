#pragma once

#include "MyLibrary/Scene/Scene.h"

class SceneGameover : public Scene
{
public:

	void Init() override;

	void Entry() override;
	void Update() override;
	void Leave() override;

	void Draw() const override;

private:



};

