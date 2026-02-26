#pragma once
#include <memory>
#include <list>
#include <vector>
#include <string>

class ActorController;
class UIController;
class Actor;
class Enemy;
class Player;
class BattleWall;
class StageManager;	

// ステージ中に起きる戦闘を管理する
class BattleManager : public std::enable_shared_from_this<BattleManager>
{
public:

	// ひとまず敵との戦闘に必要な演出とかをすべてこのクラスで管理します
	// あとで他クラスに分けると思います

	void Init(std::shared_ptr<ActorController> actors, std::shared_ptr<UIController> UI, std::weak_ptr<Player> player, const std::string& stageName);

	void Update();

	// BattleTriggerが呼ぶ
	void Battle(const int battleNum);

private:

	// 湧かした敵を見ておく
	std::list<std::weak_ptr<Enemy>> m_enemyList;
	std::shared_ptr<ActorController> m_actors;
	std::shared_ptr<UIController> m_UI;
	// 敵に渡す用
	std::weak_ptr<Player> m_player;
	bool m_isBattle = false;
	// 今の戦闘の種類
	int m_nowBattleNum = 0;

private:

	// デバッグコマンド
	// 敵全滅
	void ClearEnemy();

	// カメラ演出
};

