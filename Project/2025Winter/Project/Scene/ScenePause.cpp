#include "ScenePause.h"

#include "MyLibrary/Actor/ActorController.h"
#include "MyLibrary/UI/UIController.h"
#include "MyLibrary/UI/Canvas.h"
#include "MyLibrary/Camera/Camera.h"
#include "MyLibrary/Camera/CameraController.h"
#include "MyLibrary/UI/SelectableController.h"
#include "MyLibrary/Scene/SceneController.h"
#include "MyLibrary/UI/Image.h"
#include "MyLibrary/Utility/Game.h"
#include "MyLibrary/Shader/ShaderDraw.h"
#include "MyLibrary/Core/Application.h"
#include "MyLibrary/Core/Input.h"
#include "MyLibrary/Sound/Music.h"
#include "MyLibrary/PostEffect/PostEffectManager.h"

#include "Project/Scene/SceneConfig.h"
#include "Project/Scene/SceneMenu.h"
#include "Project/Scene/SceneTitle.h"
#include "Project/Scene/SceneGame.h"

#include <DxLib.h>

namespace
{
	const std::string kDissolveName = "Data/Image/pattern.png";

	constexpr float kDissolveSpeed = 0.04f;
	// ディゾルブはこれくらいないと縁が消えない
	constexpr float kDissolveParamMax = 1.2f;
}

ScenePause::ScenePause() :
	m_cBuff(nullptr),
	m_cBuffH(-1),
	m_dissolveTex(-1),
	m_psH(-1),
	m_renderTarget(-1),
	m_isPause(true)
{
	// MEMO(ポーズメニューの並び順)
	// 1.ゲームに戻る
	// 2.オプション
	// 3.メインメニューに戻る
	// 4.タイトルに戻る

	m_eventList["ResumeGame"] = [&]() { m_isPause = false; };
	m_eventList["GoConfig"] = [&]() { SceneController::GetInstance().StackSceneWithFade(std::make_shared<SceneConfig>()); };
	m_eventList["GoMenu"] = [&]()
		{
			// ボタンを押せなくする
			m_UI->GetCanvas("ScenePause")->GetSelectableController()->ExitFocus();
			SceneController::GetInstance().ResetSceneWithFade(std::make_shared<SceneMenu>());
		};
	m_eventList["GoTitle"] = [&]()
		{
			// ポストエフェクト消す
			PostEffectManager::GetInstance().ClearEffect();
			m_UI->GetCanvas("ScenePause")->GetSelectableController()->ExitFocus();
			SceneController::GetInstance().ResetSceneWithFade(std::make_shared<SceneTitle>());
		};
}

ScenePause::~ScenePause()
{
	DeleteGraph(m_dissolveTex);
	DeleteGraph(m_renderTarget);
	DeleteShader(m_psH);
}

void ScenePause::Init()
{
	InitScene(ToString(ScenePause));

	m_UI->GetCanvas("ScenePause")->GetSelectableController()->SelectUI("Resume");

	// シェーダー準備

	// ディゾルブの模様
	m_dissolveTex = LoadGraph(kDissolveName.c_str());
	// レンダーターゲットを作成
	m_renderTarget = MakeScreen(Game::kScreenWidth, Game::kScreenHeight, true);
	// ピクセルシェーダーを読み込み
	m_psH = LoadPixelShader("Data/Shader/PauseDissolve.pso");
	// 定数バッファを作成
	m_cBuffH = CreateShaderConstantBuffer(sizeof(CBuff));
	m_cBuff = static_cast<CBuff*>(GetBufferShaderConstantBuffer(m_cBuffH));
}

void ScenePause::Update()
{
	m_actors->Update();
	m_UI->Update();

	if (m_isPause)
	{
		m_cBuff->time += kDissolveSpeed;
		m_cBuff->time = std::min(m_cBuff->time, kDissolveParamMax);
	}
	else
	{
		m_cBuff->time -= kDissolveSpeed;
		if (m_cBuff->time < 0.0f)
		{
			// フェードなし
			SceneController::GetInstance().RemoveScene();
			return;
		}
	}

	if (Input::GetInstance().IsTrigger("Pause"))
	{
		// シーン戻る
		m_isPause = false;
	}

	UpdateShaderConstantBuffer(m_cBuffH);
}

void ScenePause::Draw() const
{
	// 描画先を切り替え
	// 一旦ほかの場所に描画して、ディゾルブ加工して描画
	SetDrawScreen(m_renderTarget);
	ClearDrawScreen();
	// 再度カメラを適用
	CameraController::GetInstance().SetCameraParam();

	m_actors->Draw();

	// 描画したらBackにシェーダーを掛けて描画
	SetDrawScreen(DX_SCREEN_BACK);
	// DX_SCREEN_BACKにも再度カメラを適用
	CameraController::GetInstance().SetCameraParam();
	SetShaderConstantBuffer(m_cBuffH, DX_SHADERTYPE_PIXEL, 4);
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, 255);
	ShaderDraw::ShaderDrawGraph(Vector2::Zero(), { Game::kScreenWidth, Game::kScreenHeight}, m_renderTarget, m_psH, m_dissolveTex);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

void ScenePause::Entry()
{
	// UI出す
	m_UI->SetVisibility(true);

	// 音量を小さく
	Music::GetInstance().SetVolume(180);
}

void ScenePause::Leave()
{
	// UI消す
	m_UI->SetVisibility(false);

	// デフォルトの音量に戻す
	Music::GetInstance().SetVolume(255);
}
