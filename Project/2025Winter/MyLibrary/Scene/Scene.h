#pragma once
#include <memory>
#include <string>
#include <vector>
#include <functional>

class ActorController;
class UIController;
class Camera;

// InitSceneのsceneNameを取得するときにお使いください
// 文字列決め打ちよりも、IDEの名前変更が可能など利点がある
#define ToString(x) #x

class Scene abstract
{
public:
	virtual ~Scene() = default;

	// シーンの基底にあるクラスを初期化する
	// Initで必ず実行してください
	void InitScene(const std::string& sceneName);
	virtual void Init() abstract;
	virtual void Update() abstract;
	virtual void Draw() const abstract;
	// UIContorllerのDrawを走らせます
	void UIDraw() const;

	virtual void Entry() abstract;
	virtual void Leave() abstract;

	// CameraControllerに新しいカメラを作って渡します
	// ふつうは実行する
	// ポーズシーンなど、ひとつ前のカメラを使いたい時は実行しない
	std::shared_ptr<Camera> CreateNewCamera();

protected:

	std::shared_ptr<ActorController> m_actors;
	std::shared_ptr<UIController> m_UI;

	// SceneInit実行前に設定すること
	std::unordered_map<std::string, std::function<void()>> m_eventList;
};