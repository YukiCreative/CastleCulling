#include "Scene.h"
#include "SceneController.h"

#include "MyLibrary/UI/FadeManager.h"
#include "MyLibrary/Camera/CameraController.h"
#include "MyLibrary/Effect/EffectManager.h"
#include "MyLibrary/PostEffect/PostEffectManager.h"

#include "Project/Scene/SceneDebug.h"
#include "Project/Scene/SceneTitle.h"

#include <cassert>

SceneController::SceneController()
{
}

SceneController& SceneController::GetInstance()
{
	static SceneController instance;
	return instance;
}

void SceneController::Init()
{
	// 最初のシーン遷移
	StackSceneWithFade(std::make_shared<SceneTitle>());
}

void SceneController::Update()
{
	if (m_scenes.empty()) return;

	m_scenes.back()->Update();
}

void SceneController::Draw() const
{
	for (const auto& scene : m_scenes)
	{
		scene->Draw();
	}
}

void SceneController::RateDraw() const
{
	for (const auto& scene : m_scenes)
	{
		scene->UIDraw();
	}
}

void SceneController::ChangeScene(std::shared_ptr<Scene> nextScene)
{
	m_scenes.back()->Leave();
	EffectManager::GetInstance().ClearEffects();
	CameraController::GetInstance().EndEase();

	// InitとEntry何が違うんだよ
	m_scenes.back() = nextScene;
	m_scenes.back()->Init();
	m_scenes.back()->Entry();
}

void SceneController::StackScene(std::shared_ptr<Scene> stackScene)
{
	if (!m_scenes.empty())
	{
		m_scenes.back()->Leave();
	}
	// スタックはエフェクトを消さない
	CameraController::GetInstance().EndEase();

	m_scenes.emplace_back(stackScene);
	m_scenes.back()->Init();
	m_scenes.back()->Entry();
}

void SceneController::RemoveScene()
{
	if (m_scenes.size() <= 1)
	{
		assert(false && "シーンが一つしかないのにRemoveしようとした");
		return;
	}

	m_scenes.back()->Leave();
	m_scenes.pop_back();
	CameraController::GetInstance().EndEase();

	m_scenes.back()->Entry();
}

void SceneController::ResetScene(std::shared_ptr<Scene> nextScene)
{
	if (!m_scenes.empty())
	{
		m_scenes.back()->Leave();
	}
	m_scenes.clear();
	EffectManager::GetInstance().ClearEffects();
	CameraController::GetInstance().EndEase();
	
	m_scenes.emplace_back(nextScene);
	m_scenes.back()->Init();
	m_scenes.back()->Entry();
}

void SceneController::StackSceneWithFade(std::shared_ptr<Scene> nextScene, const int fadeFrame)
{
	m_nextScene = nextScene;
	FadeManager::GetInstance().FadeOutIn(fadeFrame, [&]() { StackScene(m_nextScene); });
}

void SceneController::ChangeSceneWithFade(std::shared_ptr<Scene> nextScene, const int fadeFrame)
{
	m_nextScene = nextScene;
	FadeManager::GetInstance().FadeOutIn(fadeFrame, [&]() { ChangeScene(m_nextScene); });
}

void SceneController::RemoveSceneWithFade(const int fadeFrame)
{
	FadeManager::GetInstance().FadeOutIn(fadeFrame, [&]() { RemoveScene(); });
}

void SceneController::ResetSceneWithFade(std::shared_ptr<Scene> nextScene, const int fadeFrame)
{
	m_nextScene = nextScene;
	FadeManager::GetInstance().FadeOutIn(fadeFrame, [&]() { ResetScene(m_nextScene); });
}

void SceneController::Terminate()
{
	m_scenes.clear();
}
