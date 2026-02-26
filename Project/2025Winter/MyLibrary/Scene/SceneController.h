#pragma once
#include <memory>
#include <list>

class Scene;
class FadeManager;

class SceneController
{
private:
	SceneController();
	SceneController(const SceneController&) = delete;
	void operator=(const SceneController&) = delete;

public:
	static SceneController& GetInstance();

	void Init();
	void Update();
	void Draw() const;
	// Drawより後に実行するDraw
	// エフェクト描画後のUI描画などに使う																																		SceneControllerとUIを分けろって？知らんな
	void RateDraw() const;

	// フェードあり

	void StackSceneWithFade(std::shared_ptr<Scene> nextScene, const int fadeFrame = 40);
	void ChangeSceneWithFade(std::shared_ptr<Scene> nextScene, const int fadeFrame = 40);
	void RemoveSceneWithFade(const int fadeFrame = 40);
	// 今あるシーンを全て消して、新しいシーン一つだけにする
	void ResetSceneWithFade(std::shared_ptr<Scene> nextScene, const int fadeFrame = 40);

	// フェードなし

	void ChangeScene(std::shared_ptr<Scene> nextScene);
	void StackScene(std::shared_ptr<Scene> stackScene);
	void RemoveScene();
	// 今あるシーンを全て消して、新しいシーン一つだけにする
	void ResetScene(std::shared_ptr<Scene> nextScene);

	// 全シーンを解放
	// Applicationで使用
	void Terminate();

private:

	using SceneList_t = std::list<std::shared_ptr<Scene>>;
	SceneList_t m_scenes;

	// フェードアリの時は仕様上いったん保存しないと消えてしまう
	std::shared_ptr<Scene> m_nextScene;

	using FadeUpdate_t = void (SceneController::*)();
};