#pragma once
#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include "MyLibrary/Geometry/Vector2.h"

class  UIBase;
class  UIController;
struct UIStatus;

// このプロジェクトのUIをすべて把握していて、好きに生成できる
class UIGenerator
{
private:
	UIGenerator();
	UIGenerator(const UIGenerator&) = delete;
	void operator=(const UIGenerator&) = delete;

public:
	static UIGenerator& GetInstance();

	void Init();

	std::shared_ptr<UIBase> GenerateUI(std::shared_ptr<UIStatus> data, std::unordered_map<std::string, std::function<void()>> eventList);

private:

	// なが
	std::unordered_map<std::string,
		std::function<std::shared_ptr<UIBase>(std::shared_ptr<UIStatus> data,
			std::unordered_map<std::string, std::function<void()>> eventList)> > m_factory;
};

