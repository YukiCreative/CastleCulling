#include "BattleManager.h"

#include "MyLibrary/Actor/ActorController.h"
#include "MyLibrary/UI/UIController.h"
#include "MyLibrary/Actor/Actor.h"
#include "MyLibrary/Core/Input.h"
#include "MyLibrary/Sound/Music.h"
#include "MyLibrary/Sound/SoundManager.h"

#include "Project/Enemy/Enemy.h"
#include "Project/Field/BattleTrigger.h"
#include "Project/Field/BattleWall.h"
#include "Project/GameManagement/StageLoader.h"
#include "Project/GameManagement/Event/EventScene.h"
#include "Project/GameManagement/StageManager.h"
#include "Project/Player/PlayerBebugAttackCol.h"

#include <fstream>
#include <sstream>
#include <cassert>
#include <DxLib.h>

namespace
{
	const std::string kClearEventBaseName = "Data/Save/ClearEvent";
	const std::string kClearEventExtension = ".csv";

	constexpr int kMusicFadeFrame = 60;
	const std::string kBattleBGMName = "Data/BGM/Battle2.wav";
	const std::string kFieldBGM = "Data/BGM/FieldBGM.wav";

	const std::string kBattleStart = "WallStart.mp3";
}

void BattleManager::Init(std::shared_ptr<ActorController> actors, std::shared_ptr<UIController> UI, std::weak_ptr<Player> player, const std::string& stageName)
{
	m_actors = actors;
	m_player = player;
	m_UI = UI;

	// 敵の発生トリガーを生成
	StageLoader stageLoader;
	stageLoader.GenerateBattleTriggers(actors, shared_from_this(), stageName);
}

void BattleManager::Update()
{
	// そもそも戦闘が発生していなければ実行しない
	// すでに撃破演出中なら実行しない
	if (!m_isBattle) return;

	// デバッグコマンド
	// 敵を全滅させる
	if (Input::GetInstance().IsTrigger("ClearBattleEnemy"))
	{
		ClearEnemy();
	}

	bool isCleardEnemy = true;
	// 湧かした敵が全滅したか判定
	for (auto& enemy : m_enemyList)
	{
		if (enemy.expired()) continue;

		isCleardEnemy &= enemy.lock()->IsDead();
	}

	if (isCleardEnemy)
	{
		m_isBattle = false;

		std::shared_ptr<EventScene> event = std::make_shared<EventScene>();
		// 戦闘終了演出のCSVの名前はClearEvent+戦闘ID
		event->Init(kClearEventBaseName + std::to_string(m_nowBattleNum) + kClearEventExtension, m_actors, m_UI);
		m_actors->AddActor(event);
		// ここで配列をきれいにする
		m_enemyList.clear();
		// 音楽を元に戻す
		Music::GetInstance().FadeMusic(kFieldBGM, kMusicFadeFrame);
	}
}

void BattleManager::Battle(const int battleNum)
{
	// すでに戦闘中ならreturn
	if (m_isBattle) return;

	// 敵出現
	// 壁出現
	StageLoader stageLoader;
	m_enemyList = stageLoader.GenerateBattleObjects(battleNum, m_actors, m_player, m_UI);

	SoundManager::GetInstance().Play(kBattleStart);
	// 戦闘の種類を覚えておく
	m_nowBattleNum = battleNum;
	m_isBattle = true;

	// BGMを変える
	Music::GetInstance().FadeMusic(kBattleBGMName, kMusicFadeFrame);
}

void BattleManager::ClearEnemy()
{
	for (auto& enemy : m_enemyList)
	{
		if (enemy.expired()) continue;

		// 即死攻撃
		auto col = std::make_shared<PlayerDebugEliminateAttackCol>();
		col->Init();
		m_actors->AddActor(col);
	}
}
