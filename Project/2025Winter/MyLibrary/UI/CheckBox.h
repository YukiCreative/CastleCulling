#pragma once
#include "PressableUI.h"
#include <functional>

class CheckBox : public PressableUI
{
public:

	void Init(std::shared_ptr<UIStatus> data, std::function<void()> event, std::vector<std::shared_ptr<UIBase>> allUI);

private:

	void Draw() const override;

	void OnPress() override;

	void OnSelect() override;
	void OnDiselect() override;

	void SelectUpdate() override;
	void DiselectUpdate() override;

};

