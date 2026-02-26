#include "SceneTitle.h"

#include "MyLibrary/Actor/ActorController.h"
#include "MyLibrary/UI/UIController.h"
#include "MyLibrary/Camera/Camera.h"
#include "MyLibrary/Camera/CameraController.h"
#include "MyLibrary/Scene/SceneController.h"
#include "MyLibrary/UI/SelectableController.h"
#include "MyLibrary/Core/Application.h"
#include "MyLibrary/Shader/SkyBox.h"
#include "MyLibrary/Physics/Rigid.h"
#include "MyLibrary/Sound/Music.h"
#include "MyLibrary/Sound/SoundManager.h"
#include "MyLibrary/UI/Canvas.h";

#include "Project/Scene/SceneMenu.h"
#include "Project/Scene/SceneGame.h"
#include "Project/GameManagement/Event/EventScene.h"
#include "Project/Player/EventScenePlayer.h"
#include "Project/GameManagement/StageLoader.h"
#include "Project/UI/Controller/TitleUI.h"
#include "Project/UI/Dialog.h"

namespace
{
	const std::string kSkyBoxImagePath = "Data/SkyBoxTexture/SkyBox_Sunny_Daytime.png";
	const std::string kEventData = "Data/Save/TitleEvent.csv";
	const std::string kBGMPath = "Data/BGM/Title.wav";
	const std::string kStageName = "Title";
	const std::string kStartEventName = "Data/Save/GameStartEvent.csv";
	const std::string kGameStartSound = "GameStart.mp3";
}

SceneTitle::SceneTitle()
{
	// イベントを実行
	m_eventList["StartGame"] = [&]()
		{
			auto startEvent = std::make_shared<EventScene>();
			startEvent->Init(kStartEventName, m_actors, m_UI);
			m_actors->AddActor(startEvent);
			// 音鳴らす
			SoundManager::GetInstance().Play(kGameStartSound);
			// ボタンのフォーカスを解除
			m_UI->GetCanvas("SceneTitle")->GetSelectableController()->ExitFocus();
		};
	m_eventList["QuitGame"] = [&]()
		{
			// 確認ダイアログを出してから終了
			if (Dialog::Dialog("ゲームを終了しますか？"))
			{
				Application::GetInstance().QuitGame();
			}
		};
}

SceneTitle::~SceneTitle()
{
}

void SceneTitle::Init()
{
	InitScene(ToString(SceneTitle));

	m_camera = CreateNewCamera();
	m_camera->SetFoVImmediately(20.0f);
	const Vector3 cameraPos = { 200.0f, 100.0f, 0.0f };
	m_camera->SetTargetDistance(cameraPos.Magnitude());
	m_camera->SetTargetDir(cameraPos.GetNormalize());

	m_skyBox = std::make_shared<SkyBox>();
	m_skyBox->Init(kSkyBoxImagePath);

	auto player = std::make_shared<EventScenePlayer>();
	player->Init();
	player->GetRigid().SetUseGravity(false);
	player->SetDefaultAnimation("Armature|TitleIdle");
	m_actors->AddActor(player);

	// 開始時のイベントを設定
	auto titleEvent = std::make_shared<EventScene>();
	titleEvent->Init(kEventData, m_actors, m_UI);
	m_actors->AddActor(titleEvent);

	// モデルの設置機能のために使う
	StageLoader stageLoader;
	stageLoader.GenerateField(m_actors, kStageName);

	m_titleUI = std::make_shared<TitleUI>();
	m_titleUI->Init(m_UI);

	Music::GetInstance().Play(kBGMPath);
}

void SceneTitle::Update()
{
	m_skyBox->Update();
	m_actors->Update();
	m_titleUI->UpdateUIParam();
	m_UI->Update();
	CameraController::GetInstance().Update();
}

void SceneTitle::Draw() const
{
	m_skyBox->Draw();
	m_actors->Draw();
}

void SceneTitle::Entry()
{
}

void SceneTitle::Leave()
{
}
