#include "SceneMenu.h"

#include "MyLibrary/Actor/ActorController.h"
#include "MyLibrary/UI/UIController.h"
#include "MyLibrary/UI/Canvas.h"
#include "MyLibrary/Camera/Camera.h"
#include "MyLibrary/Camera/CameraController.h"
#include "MyLibrary/Scene/SceneController.h"
#include "MyLibrary/UI/SelectableController.h"
#include "MyLibrary/Core/Input.h"

#include "Project/Scene/SceneGame.h"
#include "Project/Scene/SceneConfig.h"
#include "Project/Scene/SceneTitle.h"

SceneMenu::SceneMenu()
{
	m_eventList["ChangeSceneGame"]   = [&]() {SceneController::GetInstance().ChangeSceneWithFade(std::make_shared<SceneGame>()); };
	m_eventList["ChangeSceneConfig"] = [&]() {SceneController::GetInstance().StackSceneWithFade(std::make_shared<SceneConfig>()); };
	m_eventList["ChangeSceneTitle"]  = [&]() {SceneController::GetInstance().ChangeSceneWithFade(std::make_shared<SceneTitle>()); };
}

SceneMenu::~SceneMenu()
{
}

void SceneMenu::Init()
{
	InitScene(ToString(SceneMenu));

	CreateNewCamera();

	m_UI->GetCanvas("SceneMenu")->GetSelectableController()->SelectUI("GameStart");
}

void SceneMenu::Update()
{
	m_actors->Update();
	m_UI->Update();
	CameraController::GetInstance().Update();

	// 戻るボタンが押されたらTitleへ
	if (Input::GetInstance().IsTrigger("Cancel"))
	{
		SceneController::GetInstance().ChangeSceneWithFade(std::make_shared<SceneTitle>());
		return;
	}
}

void SceneMenu::Draw() const
{
	m_actors->Draw();
}

void SceneMenu::Entry()
{
	// 可視化
	m_UI->SetVisibility(true);
}

void SceneMenu::Leave()
{
	// このシーンのUIを透明にする
	m_UI->SetVisibility(false);
}
