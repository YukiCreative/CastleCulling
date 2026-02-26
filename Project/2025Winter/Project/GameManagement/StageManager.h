#pragma once
#include <memory>
#include <string>
#include <unordered_map>
#include <functional>

class ActorController;
class UIController;
class StageLoader;
class BattleManager;
class Player;
class Timer;
class Tutorial;

// ステージの配置
// イベントの紐づけ
class StageManager : std::enable_shared_from_this<StageManager>
{
public:
	StageManager();
	~StageManager();

	void Init(std::shared_ptr<ActorController> actors, std::shared_ptr<UIController> UI, std::weak_ptr<Player> player, const std::string& stageName);

	void Update();

	// ステージをクリアしたときに呼ぶ
	// 誰かが
	void StageClear() const;

	void RecordClearTime() const;

	std::shared_ptr<Tutorial> GetTutorial() { return m_tutorial; }
private:

	std::unordered_map<std::string, std::function<void()>> m_eventMap;
	std::weak_ptr<ActorController> m_actors;
	std::shared_ptr<StageLoader> m_stageLoader;
	std::shared_ptr<BattleManager> m_battle;
	std::shared_ptr<Tutorial> m_tutorial;

	// クリアタイム記録する
	int m_timer = 0;

};