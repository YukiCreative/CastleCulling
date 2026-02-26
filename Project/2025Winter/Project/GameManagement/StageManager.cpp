#include "StageManager.h"


#include "MyLibrary/Actor/ActorController.h"
#include "MyLibrary/Scene/SceneController.h"

#include "Project/GameManagement/StageLoader.h"
#include "Project/GameManagement/BattleManager.h"
#include "Project/GameManagement/Tutorial.h"
#include "Project/Scene/SceneResult.h"
#include "Project/GameManagement/GameStatus.h"

#include <fstream>
#include <cassert>

namespace
{
	const std::string kFilePath = "Data/Save/ClearTime.dat";
}

StageManager::StageManager()
{
	m_eventMap["Clear"] = [&]() { SceneController::GetInstance().ChangeSceneWithFade(std::make_shared<SceneResult>()); };

	m_eventMap["MoveTutorial"] = [&]()
		{
			m_tutorial->ActivateEvent("Move");
		};
	m_eventMap["AttackTutorial"] = [&]()
		{
			m_tutorial->ActivateEvent("Attack");
		};
	m_eventMap["CameraTutorial"] = [&]()
		{
			m_tutorial->ActivateEvent("Camera");
		};
	m_eventMap["DeleteTutorial"] = [&]()
		{
			// UI表示を消す
			m_tutorial->Delete();
		};
}

StageManager::~StageManager()
{
}

void StageManager::Init(std::shared_ptr<ActorController> actors, std::shared_ptr<UIController> UI, std::weak_ptr<Player> player, const std::string& stageName)
{
	m_actors = actors;

	// ステージを生成
	StageLoader stageLoader;
	stageLoader.GenerateField(actors, stageName);

	// 敵の湧き情報を読み込む＆戦闘が発生するトリガーを設置
	m_battle = std::make_shared<BattleManager>();
	m_battle->Init(actors, UI, player, stageName);

	// ステージイベントを生成
	stageLoader.GenerateStageTriggers(m_eventMap, actors, stageName);

	// チュートリアルのクラス
	m_tutorial = std::make_shared<Tutorial>();
	m_tutorial->Init(UI);
}

void StageManager::Update()
{
	m_battle->Update();
	m_tutorial->Update();

	// ゲームクリアしたらゲームクリア
	if (GameStatus::GetGameState() == GameStatus::Statement::kCleared)
	{
		StageClear();
		GameStatus::GetGameState() = GameStatus::Statement::kOutGame;
	}

	++m_timer;
}

void StageManager::StageClear() const
{
	RecordClearTime();
}

void StageManager::RecordClearTime() const
{
	// クリアタイムを記録する

	std::ofstream file(kFilePath, std::ios::binary);

	if (!file.is_open())
	{
		assert(false && "ファイルが開けなかった");
		return;
	}

	file.write(reinterpret_cast<const char*>(&m_timer), sizeof(int));

	file.close();
}