#pragma once
#include <string>
#include <unordered_map>
#include <functional>
#include <list>

#include "MyLibrary/Actor/Actor.h"

class ActorController;
class Scene;
struct EventDatas;
struct EventBehavior;
class Player;
class EventTaskBase;
class UIController;

// カメラの移動とかを読み込んで再生する
class EventScene : public Actor
{
public:

	EventScene();

	void Init(const std::string& loadData, std::shared_ptr<ActorController> controller, std::shared_ptr<UIController> UI);
	void Update() override;
	void Draw() const override;

	void CommitMove() override;

private:

	std::shared_ptr<EventDatas> m_eventDatas;
	std::unordered_map<std::string, std::function<void(std::shared_ptr<EventBehavior>)>> m_behaviorMap;

	// イベントが始まってからの時間
	int m_frame = 0;
	// このイベントシーンで作ったカメラの数
	int m_cameraCount = 0;
	// このイベントシーンの総時間
	int m_eventTotalFrame = 0;

	// 文字列とシーンのインスタンス生成を紐づける
	std::unordered_map<std::string, std::function<std::shared_ptr<Scene>()>> m_sceneFactory;
	std::shared_ptr<ActorController> m_actors;
	std::shared_ptr<UIController> m_UI;

	std::weak_ptr<Player> m_player;

	// イベントシーンの処理の配列
	// 終わったらtrueを返す
	std::list<std::shared_ptr<EventTaskBase>> m_taskList;

private:

	// 長いので分ける
	void InitMap();

	void EndEvent();
};

