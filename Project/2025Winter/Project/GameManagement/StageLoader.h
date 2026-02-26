#pragma once

#include "MyLibrary/Geometry/Vector3.h"
#include "Project/CSV/StageObjectStatus.h"

#include <memory>
#include <unordered_map>
#include <functional>
#include <vector>
#include <string>

class ActorController;
class Actor;
class BattleManager;
class Enemy;
class Player;
class UIController;
struct BattleObjectStatus;

// ファイルからステージの配置データを読み込んでその通りに配置します
class StageLoader
{
public:
	StageLoader();

	// 当たり判定のある地形の生成
	void GenerateField(std::shared_ptr<ActorController> actors, const std::string& stageName);
	// 敵を返します
	// 壁の参照も返します
	std::list<std::weak_ptr<Enemy>> GenerateBattleObjects(const int battleNum, std::shared_ptr<ActorController> actors, std::weak_ptr<Player> player, std::shared_ptr<UIController> ui);
	// 戦闘イベント生成
	void GenerateBattleTriggers(std::shared_ptr<ActorController> actors, std::shared_ptr<BattleManager> battle, const std::string& stageName);
	// 戦闘でないイベント作成
	void GenerateStageTriggers(std::unordered_map<std::string, std::function<void()>> events, std::shared_ptr<ActorController> actors, const std::string& stageName);

private:

	// 生成する関数を書くやつ
	static std::unordered_map<std::string,
		std::function<std::shared_ptr<Actor>(const BattleObjectStatus&,
			std::weak_ptr<Player> player,
			std::weak_ptr<ActorController> actors,
			std::weak_ptr<UIController> ui) >> s_battleFactoryMap;

	// フィールド生成
	static std::unordered_map<std::string,
		std::function<std::shared_ptr<Actor>(const StageObjectStatus&)>> s_fieldFactory;
};

