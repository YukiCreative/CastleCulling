#pragma once

#include "MyLibrary/Actor/Actor.h"

#include <unordered_map>
#include <functional>
#include <memory>

class ActorController;
class UIController;
class Canvas;
class UIImage;

// チュートリアルを表示したい
class Tutorial
{
public:

	Tutorial();

	void Init(std::weak_ptr<UIController> ui);
	void Update();

	// チュートリアルイベントを表示
	void ActivateEvent(const std::string& name);

	// 消す
	void Delete();

private:

	std::unordered_map<std::string, std::function<void()>> m_tutorialEvents;
	std::weak_ptr<UIController> m_UI;
	// 操作ガイドは一度に一つしか出ないようにする
	std::weak_ptr<Canvas> m_tutoCanvas;
	std::weak_ptr<UIImage> m_tutoUI;
	std::weak_ptr<Canvas> m_beforeCanvas;
	std::weak_ptr<UIImage> m_beforeUI;
	float m_timer = 0.0f;
	bool m_isAppear = false;

private:
};

