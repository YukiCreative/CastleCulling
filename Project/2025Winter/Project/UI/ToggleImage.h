#pragma once
#include "MyLibrary/UI/UIBase.h"

// ON OFFØ‚è‘Ö‚í‚é‰æ‘œ
class ToggleImage : public UIBase
{
public:
	ToggleImage();

	void Init(std::shared_ptr<UIStatus> data);
	void Update() override;
	void Draw() const override;

	// ‰æ‘œ‚ğØ‚è‘Ö‚¦‚é
	void Toggle();

	bool IsOn() const { return m_isOn; }

	void Commit() override;

private:

	std::shared_ptr<Image> m_img;
	// on‚È‚Ì‚©Aoff‚È‚Ì‚©
	bool m_isOn = false;
};

