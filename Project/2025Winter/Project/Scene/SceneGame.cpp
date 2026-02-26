#include "SceneGame.h"
#include "MyLibrary/Scene/SceneController.h"
#include "MyLibrary/Actor/ActorController.h"
#include "MyLibrary/Camera/Camera.h"
#include "MyLibrary/Camera/CameraController.h"
#include "MyLibrary/Core/Input.h"
#include "MyLibrary/UI/UIController.h"
#include "MyLibrary/UI/SelectableController.h"
#include "MyLibrary/Time/TimeScale.h"
#include "MyLibrary/Shader/SkyBox.h"
#include "MyLibrary/Sound/Music.h"
#include "MyLibrary/PostEffect/PostEffectManager.h"

#include "Project/Player/Player.h"
#include "Project/Field/Field.h"
#include "Project/Scene/ScenePause.h" 
#include "Project/Enemy/GroundZako/GRoundZako.h"
#include "Project/GameManagement/StageManager.h"
#include "Project/Enemy/EnemyAttackCol.h"
#include "Project/UI/Controller/PlayerUI.h"
#include "Project/UI/UIBar.h"
#include "Project/UI/UIImage.h"
#include "Project/GameManagement/Event/EventScene.h"
#include "Project/GameManagement/Tutorial.h"
#include <DxLib.h>

namespace
{
	// DEBUG
	constexpr float kTimeScaleUnit = 0.9f;
	const std::string kDebugSceneEvent = "Data/Save/DebugSceneEvent.csv";

	const std::string kSkyBoxImagePath = "Data/SkyBoxTexture/SkyBox_Sunny_Daytime.png";

	const std::string kGameBGMPath = "Data/BGM/FieldBGM.wav";

	// 今はステージが一つしかないので定数
	const std::string& kStageName = "Stage1";
}

SceneGame::SceneGame()
{
}

SceneGame::~SceneGame()
{
}

void SceneGame::Init()
{
	InitScene(ToString(SceneGame));

	m_skyBox = std::make_shared<SkyBox>();
	m_skyBox->Init(kSkyBoxImagePath);

	auto player = std::make_shared<Player>();
	player->Init(m_actors);
	m_actors->AddActor(player);
	m_player = player;

	// ステージ
	m_stage = std::make_shared<StageManager>();
	m_stage->Init(m_actors, m_UI, player, kStageName);

	m_playerUI = std::make_shared<PlayerUI>();
	m_playerUI->Init(player, m_UI);

	// 音楽流す
	Music::GetInstance().Play(kGameBGMPath);
}

void SceneGame::Update()
{
	m_skyBox->Update();
	m_actors->Update();
	m_UI->Update();
	CameraController::GetInstance().Update();
	m_stage->Update();
	m_playerUI->UpdateUIParam();

	// ポーズシーン遷移
	auto& input = Input::GetInstance();
	if (input.IsTrigger("Pause"))
	{
		SceneController::GetInstance().StackScene(std::make_shared<ScenePause>());
		return;
	}

#if _DEBUG
	DebugUpdate();
#endif
}

void SceneGame::Draw() const
{
	m_skyBox->Draw();
	m_actors->Draw();

#if _DEBUG
	DrawFormatString(0, 0, 0xffffff, "ドローコール%d回", GetDrawCallCount());
	DrawFormatString(0, 15, 0xffffff, "FPS：%f", GetFPS());
#endif
}

void SceneGame::Entry()
{
}

void SceneGame::Leave()
{
}

// デバッグでのみ使用するインクルード
// 後で消すこと!
#include "Project/Scene/SceneResult.h"
#include "Project/Scene/SceneGameover.h"

void SceneGame::DebugUpdate()
{
	auto& input = Input::GetInstance();

	// DEBUG
	auto& time = TimeScale::GetInstance();

	if (input.IsTrigger("UpTimeScale"))
	{
		time.SetTimeScale(time.GetTimeScale() + kTimeScaleUnit);
	}
	if (input.IsTrigger("DownTimeScale"))
	{
		time.SetTimeScale(time.GetTimeScale() - kTimeScaleUnit);
	}

	// デバッグイベントシーン再生
	if (input.IsTrigger("DebugEventScene"))
	{
		auto event = std::make_shared<EventScene>();
		event->Init(kDebugSceneEvent, m_actors, m_UI);
		// actorsのUpdate関数内ではないので、AddActorして要素数が変化しても問題ない
		m_actors->AddActor(event);
	}

	if (CheckHitKey(KEY_INPUT_6))
	{
		SceneController::GetInstance().StackSceneWithFade(std::make_shared<SceneResult>());
		return;
	}

	if (CheckHitKey(KEY_INPUT_7))
	{
		SceneController::GetInstance().StackSceneWithFade(std::make_shared<SceneGameover>());
		return;
	}
}