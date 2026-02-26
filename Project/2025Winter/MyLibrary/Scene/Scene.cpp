#include "Scene.h"

#include "MyLibrary/Actor/ActorController.h"
#include "MyLibrary/Camera/Camera.h"
#include "MyLibrary/Camera/CameraController.h"
#include "MyLibrary/UI/UIController.h"

void Scene::InitScene(const std::string& sceneName)
{
	m_actors = std::make_shared<ActorController>();
	m_actors->Init();

	m_UI = std::make_shared<UIController>();
	m_UI->Init(sceneName, m_eventList);
}

void Scene::UIDraw() const
{
	m_UI->Draw();
}

std::shared_ptr<Camera> Scene::CreateNewCamera()
{
	auto camera = std::make_shared<Camera>();
	camera->Init();
	CameraController::GetInstance().ChangeCamera(camera);
	return camera;
}
