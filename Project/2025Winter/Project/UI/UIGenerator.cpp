#include "UIGenerator.h"
#include "MyLibrary/UI/Button.h"

#include "Project/CSV/UIStatus.h"
#include "Project/UI/UIImage.h"
#include "Project/UI/ToggleImage.h"
#include "Project/UI/UIBar.h"
#include "Project/UI/UIDirectionalInput.h"
#include "Project/UI/UIText.h"

#include <cassert>

UIGenerator::UIGenerator()
{
}

UIGenerator& UIGenerator::GetInstance()
{
	static UIGenerator instance;
	return instance;
}

void UIGenerator::Init()
{
	// ここはどうしても人の手で列挙していかないといけない
	m_factory["Button"] =
	{
		[] (std::shared_ptr<UIStatus> data, std::unordered_map<std::string, std::function<void()>> eventList)
		{
			std::shared_ptr<Button> button = std::make_shared<Button>();
			assert(eventList.contains(data->eventID) && "存在しないイベントID");
			button->Init(data, eventList[data->eventID]);
			return button;
		}
	};
	m_factory["Image"] =
	{
		[](std::shared_ptr<UIStatus> data, std::unordered_map<std::string, std::function<void()>> eventList)
		{
			std::shared_ptr<UIImage> img = std::make_shared<UIImage>();
			img->Init(data);
			return img;
		}
	};
	m_factory["ToggleImage"] =
	{
		[](std::shared_ptr<UIStatus> data, std::unordered_map<std::string, std::function<void()>> eventList)
		{
			std::shared_ptr<ToggleImage> img = std::make_shared<ToggleImage>();
			img->Init(data);
			return img;
		}
	};
	m_factory["UIBar"] =
	{
		[](std::shared_ptr<UIStatus> data, std::unordered_map<std::string, std::function<void()>> eventList)
		{
			std::shared_ptr<UIBar> img = std::make_shared<UIBar>();
			img->Init(data);
			return img;
		}
	};
	m_factory["UIDirectionalInput"] =
	{
		[](std::shared_ptr<UIStatus> data, std::unordered_map<std::string, std::function<void()>> eventList)
		{
			std::shared_ptr<UIDirectionalInput> img = std::make_shared<UIDirectionalInput>();
			img->Init(data, eventList);
			return img;
		}
	};
	m_factory["UIText"] =
	{
		[](std::shared_ptr<UIStatus> data, std::unordered_map<std::string, std::function<void()>> eventList)
		{
			std::shared_ptr<UIText> img = std::make_shared<UIText>();
			img->Init(data);
			return img;
		}
	};
}

std::shared_ptr<UIBase> UIGenerator::GenerateUI(std::shared_ptr<UIStatus> data, std::unordered_map<std::string, std::function<void()>> eventList)
{
	if (!m_factory.contains(data->kind))
	{
		assert(false && "キーがファクトリに存在しなかった");
		return nullptr;
	}
	
	return m_factory[data->kind](data, eventList);
}