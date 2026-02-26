#pragma once
#include "MyLibrary/Scene/Scene.h"

class SkyBox;
class EventScene;
class TitleUI;

// ƒ^ƒCƒgƒ‹‚Å‚·
class SceneTitle : public Scene
{
public:
	SceneTitle();
	~SceneTitle();

	void Init() override;
	void Update() override;
	void Draw() const override;

	void Entry() override;
	void Leave() override;

private:

	std::shared_ptr<SkyBox> m_skyBox;
	std::shared_ptr<Camera> m_camera;
	std::shared_ptr<TitleUI> m_titleUI;
};

