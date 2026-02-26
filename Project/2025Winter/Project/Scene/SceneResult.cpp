#include "SceneResult.h"

#include "MyLibrary/Actor/ActorController.h"
#include "MyLibrary/UI/UIController.h"
#include "MyLibrary/UI/Canvas.h"
#include "MyLibrary/Core/Input.h"
#include "MyLibrary/Scene/SceneController.h"
#include "MyLibrary/UI/SelectableController.h"
#include "MyLibrary/Sound/Music.h"
#include "MyLibrary/PostEffect/PostEffectManager.h"

#include "Project/UI/Controller/ResultUI.h"

#include "SceneTitle.h"

#include <fstream>
#include <DxLib.h>
#include <cassert>

namespace
{
	const std::string kClearTimeFile = "Data/Save/ClearTime.dat";
	const std::string kBGMPath = "Data/BGM/Result.wav";
}

SceneResult::SceneResult()
{
	// タイトルに戻る
	m_eventList["GoTitle"] = [&]() 
		{
			SceneController::GetInstance().ResetSceneWithFade(std::make_shared<SceneTitle>()); 
			// ポストエフェクト消す
			PostEffectManager::GetInstance().ClearEffect();
		};
}

void SceneResult::Init()
{
	InitScene(ToString(SceneResult));

	m_UI->GetCanvas("SceneResult")->GetSelectableController()->SelectUI("GoTitle");

	LoadClearTime();

	m_resultUI = std::make_shared<ResultUI>();
	m_resultUI->Init(m_UI, m_clearTime);

	Music::GetInstance().Play(kBGMPath);
}


void SceneResult::Update()
{
	m_actors->Update();
	m_UI->Update();
}

void SceneResult::Draw() const
{
	m_actors->Draw();

#if _DEBUG
	// 分表記にして表示
	int totalSecond = m_clearTime / 60;
	int minutes = totalSecond / 60;
	int second = totalSecond - minutes * 60;
	DrawString(0,0,"リザルトシーンです",0xffffff);
	DrawFormatString(0, 15, 0xffffff, "クリアタイム %d:%d", minutes, second);
#endif
}

void SceneResult::Entry()
{
}

void SceneResult::Leave()
{
}

void SceneResult::LoadClearTime()
{
	std::ifstream file(kClearTimeFile, std::ios::binary);

	assert(file.is_open() && "ファイルが開けなかった");

	file.read(reinterpret_cast<char*>(&m_clearTime), sizeof(int));

	file.close();
}