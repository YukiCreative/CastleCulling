#include "Application.h"
#include "Input.h"
#include "MyLibrary/Effect/EffectManager.h"
#include "MyLibrary/Scene/SceneController.h"
#include "MyLibrary/Sound/SoundManager.h"
#include "MyLibrary/Sound/Music.h"
#include "MyLibrary/Utility/Game.h"
#include "MyLibrary/Utility/MyRandom.h"
#include "MyLibrary/Camera/CameraController.h"
#include "MyLibrary/Camera/Camera.h"
#include "MyLibrary/UI/FadeManager.h"
#include "MyLibrary/Model/ModelStore.h"
#include "MyLibrary/UI/Button.h"
#include "MyLibrary/Model/TransparentDraw.h"
#include "MyLibrary/PostEffect/PostEffectManager.h"
#include "MyLibrary/Shader/ShadowMap.h"

#include "Project/Config/ConfigDataHolder.h"
#include "Project/UI/UIGenerator.h"

#include "resource.h"

#include <DxLib.h>
#include <EffekseerForDXLib.h>

namespace
{
#if _DEBUG
	// コンソール用
	FILE* in = 0;
	FILE* out = 0;
#endif

// Releaseのデバッグ表示がない状態でもポーズできるように独立
#define USE_DEBUG_PAUSE true

	constexpr LONGLONG kWaitTime = 16667;

	// ここに書いていいかわからないシャドウマップの定数
	const Vector3 kShadowAreaMin = { -2000.0f, -1000.0f, -2000.0f };
	const Vector3 kShadowAreaMax = {  2000.0f,  1000.0f,  2000.0f };
	const Vector3 kLightDir = Vector3{1.0f,-2.0f,1.0f}.GetNormalize();
	constexpr int kShadowMapTextureSize = 4096;
}

Application::Application() :
	m_isRunning(true),
	m_isPause(false)
{
}

bool Application::DebugPause()
{
	// ポーズなら、ポーズボタンを押したら解除
	// また、コマ送りボタンで一回だけUpdateを実行

	// ポーズでなければ、ポーズボタンを押したら実行が止まる

	auto& input = Input::GetInstance();

	if (m_isPause)
	{
		if (input.IsTrigger("DebugPause"))
		{
			m_isPause = false;
			return false;
		}
		if (input.IsTrigger("FrameFoward"))
		{
			return false;
		}

		return true;
	}
	else
	{
		if (input.IsTrigger("DebugPause"))
		{
			m_isPause = true;
			return true;
		}

		return false;
	}
}

Application& Application::GetInstance()
{
	static Application instance;
	return instance;
}

bool Application::Init()
{
	/*コンソールDebug用*/
#if _DEBUG
	AllocConsole();							// コンソール
	freopen_s(&out, "CON", "w", stdout);	// stdout
	freopen_s(&in, "CON", "r", stdin);		// stdin
#endif

	// 一時的　バックグラウンド
	// BGMがループするかの確認に使いました
	SetAlwaysRunFlag(false);

	// ウィンドウ名とアイコン設定
	SetMainWindowText("CastleCulling");
	SetWindowIconID(IDI_ICON1);

	// 決まった値にしている
	SetGraphMode(Game::kScreenWidth, Game::kScreenHeight, Game::kColorBitDepth);

	// DxLibの初期化で、エラったら即異常値を返す
	if (DxLib_Init() == -1) return false;
	// フルスクかどうかのデフォルトはヘッダに書いている
	ChangeWindowMode(m_isWindowMode);

	// 裏画面に描画します
	SetDrawScreen(DX_SCREEN_BACK);

	// 描画設定
	SetUseZBuffer3D(true);
	SetWriteZBuffer3D(true);
	SetUseBackCulling(true);
	// こっちのほうがきれいかも
	SetUsePixelLighting(true);
	// 画像が綺麗になります(ドット絵は例外)
	SetDrawMode(DX_DRAWMODE_BILINEAR);

	// 乱数を初期化
	MyRandom::GetInstance().Init();
	// 設定をロード
	ConfigDataHolder::GetInstance().LoadData();
	// 生成マップを初期化
	UIGenerator::GetInstance().Init();

	m_rt = MakeScreen(Game::kScreenWidth, Game::kScreenHeight);

	return true;
}

void Application::Run()
{
	FadeManager& fade = FadeManager::GetInstance();
	fade.Init();
	SceneController& scenes = SceneController::GetInstance();
	scenes.Init();
	Input& input = Input::GetInstance();
	input.Init();
	// フルスクリーン切り替えのためのキーイベントを登録
	input.AddEvent("ToggleFullScreen", InputDevice(input.m_checkFunctinMap["Keyboard"], KEY_INPUT_B));
	EffectManager& effect = EffectManager::GetInstance();
	effect.Init();
	SoundManager& sound = SoundManager::GetInstance();
	sound.Init();
	Music& music = Music::GetInstance();
	music.Init();
	PostEffectManager& postEffect = PostEffectManager::GetInstance();
	postEffect.Init();
	ShadowMap& shadow = ShadowMap::GetInstance();
	shadow.Init(kShadowAreaMin, kShadowAreaMax, kShadowMapTextureSize, kLightDir);

	// ゲームループ
	while (ProcessMessage() == 0)
	{
		// 開始時のコンピュータの時間を取得
		long long beforFrameTime = GetNowHiPerformanceCount();

		input.Update();

		// もしFキーが押されていたらフルスクリーン切り替え
		if (input.IsTrigger("ToggleFullScreen"))
		{
			m_isWindowMode = !m_isWindowMode;
			ChangeWindowMode(m_isWindowMode);
		}

#if USE_DEBUG_PAUSE
		// デバッグの一時停止処理
		if (DebugPause())
		{	
			// 60fpsになるように調整してる
			while (GetNowHiPerformanceCount() - beforFrameTime < 1.0f / Game::kFrameRate * 1000000);

			continue;
		}
#endif

		// 画面をきれいに
		ClearDrawScreen();

		// 今までのカメラ設定を反映
		auto camera = CameraController::GetInstance().GetCurrentCamera();
		if (camera)
		{
			camera->Commit();
		}

		// ここにゲームの処理を書く
		scenes.Update();
		effect.Update();

		// 影描画
		shadow.StartShadowMapDraw();

		// 物体の影
		scenes.Draw();
		// 透過モデルの影
		TransparentDraw::GetInstance().Draw();

		shadow.EndShadowMapDraw();

		scenes.Draw();
		// エフェクト
		effect.Draw();
		// 透過モデルの描画
		TransparentDraw::GetInstance().Draw();

		// UI描画
		scenes.RateDraw();

		// フェードには負けてほしいのでこの位置に
		postEffect.Update();
		postEffect.Draw();

		// 画面フェード
		fade.Update();
		fade.Draw();

		// 音
		sound.Update();
		music.Update();

		// 描画した裏画面を反映
		ScreenFlip();

		// 60fpsになるように調整してる
		while (GetNowHiPerformanceCount() - beforFrameTime < 1.0f / Game::kFrameRate * 1000000);

		// 終了命令が出ていたらループを抜ける
		if (!m_isRunning) break;
	}
}

void Application::Tarminate() const
{
	// レンダーターゲット解放
	DeleteGraph(m_rt);

	// Staticな変数を解放する
	Button::DeletePSH();

	// モデル開放
	ModelStore::GetInstance().End();

	// 一応
	MV1InitModel();
	InitGraph();
	InitShader();
	InitSoundMem();
	InitMusicMem();

	// Effekseerのあとしまつ
	Effkseer_End();

	// DxLibの終了処理
	DxLib_End();

#if _DEBUG//コンソールDebug用
	fclose(out); fclose(in); FreeConsole();//コンソール解放
#endif
}

void Application::QuitGame()
{
	m_isRunning = false;
}