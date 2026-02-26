#include "StageLoader.h"

#include "MyLibrary/Actor/ActorController.h"
#include "MyLibrary/Actor/Actor.h"
#include "MyLibrary/CSV/CSVLoader.h"

#include "Project/Field/StageTrigger.h"
#include "Project/Field/Field.h"
#include "Project/Field/StageEffect.h"
#include "Project/Enemy/GroundZako/GroundZako.h"
#include "Project/Enemy/FlyingZako/FlyingZako.h"
#include "Project/Enemy/GroundElite/GroundElite.h"
#include "Project/Enemy/EnemyBoss/EnemyBoss.h"
#include "Project/Field/BattleWall.h"
#include "Project/Field/BattleTrigger.h"
#include "Project/CSV/StageTriggerData.h"
#include "Project/CSV/BattleObjectStatus.h"

#include <DxLib.h>
#include <string>
#include <fstream>
#include <cassert>
#include <sstream>

namespace
{
	const std::string kFieldHeader = "Kind,PosX,PosY,PosZ,RotateX,RotateY,RotateZ,ScaleX,ScaleY,ScaleZ,Path";
	const std::string kBattleHeader = "Kind,PosX,PosY,PosZ,RotateX,RotateY,RotateZ,ScaleX,ScaleY,ScaleZ";
	const std::string kStageTriggerHeader = "PosX,PosY,PosZ,RotateX,RotateY,RotateZ,ScaleX,ScaleY,ScaleZ,EventName";
	const std::string kBattleTriggerHeader = "PosX,PosY,PosZ,RotateX,RotateY,RotateZ,ScaleX,ScaleY,ScaleZ";
	const std::string kFieldLoadPath = "Data/Save/Field_";
	const std::string kBattleLoadPath = "Data/Save/Battle";
	const std::string kTriggerLoadPath = "Data/Save/Trigger_";
	const std::string kBattleTriggerPath = "Data/Save/BattleTrigger_";
	const std::string kDataExtension = ".csv";

	const std::string kModelLoadPath = "Data/Model/";
	const std::string kModelExtension = ".mv1";
}

std::unordered_map<std::string, std::function<std::shared_ptr<Actor>(const BattleObjectStatus&, std::weak_ptr<Player> player, std::weak_ptr<ActorController> actors, std::weak_ptr<UIController> ui)>> StageLoader::s_battleFactoryMap{};

std::unordered_map<std::string, std::function<std::shared_ptr<Actor>(const StageObjectStatus&)>> StageLoader::s_fieldFactory{};

StageLoader::StageLoader()
{
	// 初回のみ代入

	if (s_fieldFactory.empty())
	{
		s_fieldFactory["Field"] = [&](const StageObjectStatus& status)
			{
				auto field = std::make_shared<Field>();
				field->Init(status);

				return field;
			};
		s_fieldFactory["Effect"] = [&](const StageObjectStatus& status)
			{
				auto field = std::make_shared<StageEffect>();
				field->Init(status);

				return field;
			};
	}

	// なぜここに敵の生成情報を？
	if (s_battleFactoryMap.empty())
	{
		s_battleFactoryMap["GroundZako"] =
		{
			[&](const BattleObjectStatus& status, std::weak_ptr<Player> player, std::weak_ptr<ActorController> actors, std::weak_ptr<UIController> ui)
			{
				auto instance = std::make_shared<GroundZako>();
				instance->SetPlayerRef(player);
				instance->SetActorControllerRef(actors);
				instance->InitUI(ui);
				instance->Init(status);
				return instance;
			}
		};
		s_battleFactoryMap["FlyingZako"] =
		{
			[&](const BattleObjectStatus& status, std::weak_ptr<Player> player, std::weak_ptr<ActorController> actors, std::weak_ptr<UIController> ui)
			{
				auto instance = std::make_shared<FlyingZako>();
				instance->SetPlayerRef(player);
				instance->SetActorControllerRef(actors);
				instance->InitUI(ui);
				instance->Init(status);
				return instance;
			}
		};
		s_battleFactoryMap["GroundElite"] =
		{
			[&](const BattleObjectStatus& status, std::weak_ptr<Player> player, std::weak_ptr<ActorController> actors, std::weak_ptr<UIController> ui)
			{
				auto instance = std::make_shared<GroundElite>();
				instance->SetPlayerRef(player);
				instance->SetActorControllerRef(actors);
				instance->InitUI(ui);
				instance->Init(status);
				return instance;
			}
		};
		s_battleFactoryMap["EnemyBoss"] =
		{
			[&](const BattleObjectStatus& status, std::weak_ptr<Player> player, std::weak_ptr<ActorController> actors, std::weak_ptr<UIController> ui)
			{
			auto instance = std::make_shared<EnemyBoss>();
				instance->SetPlayerRef(player);
				instance->SetActorControllerRef(actors);
				instance->InitUI(ui);
				instance->Init(status);
				return instance;
			}
		};
		s_battleFactoryMap["BattleWall"] =
		{
			[&](const BattleObjectStatus& status, std::weak_ptr<Player> player, std::weak_ptr<ActorController> actors, std::weak_ptr<UIController> ui)
			{
				auto instance = std::make_shared<BattleWall>();
				instance->Init(status);
				return instance;
			}
		};
	}
}

std::list<std::weak_ptr<Enemy>> StageLoader::GenerateBattleObjects(const int battleNum, std::shared_ptr<ActorController> actors, std::weak_ptr<Player> player, std::shared_ptr<UIController> ui)
{
	std::string loadPath = kBattleLoadPath + std::to_string(battleNum) + kDataExtension;

	CSVLoader loader;
	CSVBaseData read = loader.LoadCSV(loadPath, kBattleHeader);

	std::list<std::weak_ptr<Enemy>> enemyList;

	for (auto& baseData : read.data)
	{
		// 変換コンストラクタで変換
		BattleObjectStatus status = baseData;

		// 手に入れたデータでオブジェクトを生成
		// 名前に応じて生成
		if (!s_battleFactoryMap.contains(status.kind))
		{
			assert(false && "ファクトリが存在しない");
			return enemyList;
		}
		auto spawnActor = s_battleFactoryMap.at(status.kind)(status, player, actors, ui);
		actors->AddActor(spawnActor);

		// 敵だったら敵リストに追加
		if (spawnActor->GetKind() == ActorKind::kEnemy)
		{
			enemyList.emplace_back(std::static_pointer_cast<Enemy>(spawnActor));
		}
	}

	return enemyList;
}

void StageLoader::GenerateBattleTriggers(std::shared_ptr<ActorController> actors, std::shared_ptr<BattleManager> battle, const std::string& stageName)
{
	std::string loadPath = kBattleTriggerPath + stageName + kDataExtension;

	std::ifstream input(loadPath);

	std::string header;
	std::getline(input, header);
	if (!input || header != kBattleTriggerHeader)
	{
		assert(false && "ステージイベント情報が読み込めなかった");
		return;
	}

	std::string stringBuf;
	int triggerNum = 0;

	while (std::getline(input, stringBuf))
	{
		std::istringstream iStream(stringBuf);

		// 読み込む
		// トリガーの箱の拡大率はXYZで違う
		std::string posX, posY, posZ, rotateX, rotateY, rotateZ, scaleX, scaleY, scaleZ;
		std::getline(iStream, posX, ',');
		std::getline(iStream, posY, ',');
		std::getline(iStream, posZ, ',');
		std::getline(iStream, rotateX, ',');
		std::getline(iStream, rotateY, ',');
		std::getline(iStream, rotateZ, ',');
		std::getline(iStream, scaleX, ',');
		std::getline(iStream, scaleY, ',');
		std::getline(iStream, scaleZ, ',');

		Transform status{};
		status.pos.x = stof(posX);
		status.pos.y = stof(posY);
		status.pos.z = stof(posZ);
		status.euler.x = stof(rotateX);
		status.euler.y = stof(rotateY);
		status.euler.z = stof(rotateZ);
		status.scale.x = stof(scaleX);
		status.scale.y = stof(scaleY);
		status.scale.z = stof(scaleZ);

		// 生成
		std::shared_ptr<BattleTrigger> trigger = std::make_shared<BattleTrigger>();
		trigger->Init(triggerNum, status, battle);

		actors->AddActor(trigger);

		++triggerNum;
	}
}

void StageLoader::GenerateStageTriggers(std::unordered_map<std::string, std::function<void()>> events, std::shared_ptr<ActorController> actors, const std::string& stageName)
{
	std::string loadPath = kTriggerLoadPath + stageName + kDataExtension;

	CSVLoader loader;
	auto loadResult = loader.LoadCSV(loadPath, kStageTriggerHeader);

	for (auto& baseData : loadResult.data)
	{
		// 変換
		StageTriggerData converted = baseData;

		// 生成
		std::shared_ptr<StageTrigger> trigger = std::make_shared<StageTrigger>();
		trigger->Init(events, converted);

		actors->AddActor(trigger);
	}
}

void StageLoader::GenerateField(std::shared_ptr<ActorController> actors, const std::string& stageName)
{
	std::string loadPath = kFieldLoadPath + stageName + kDataExtension;

	CSVLoader loader;
	auto loadResult = loader.LoadCSV(loadPath, kFieldHeader);

	// 一つ一つフィールドのデータを変換
	for (auto& baseData : loadResult.data)
	{
		// 変換
		StageObjectStatus status = baseData;

		// 例外処理
		if (!s_fieldFactory.contains(status.kind))
		{
			assert(false && "ファクトリが存在しない");
			return;
		}

		// 種類に応じて生成する
		actors->AddActor(s_fieldFactory[status.kind](status));
	}
}