#pragma once

#include "MyLibrary/UI/UIBase.h"

// •¶Žš‚ð‚ ‚Â‚©‚¤UI 
class UIText : public UIBase
{
public:

	~UIText();

	void Init(std::shared_ptr<UIStatus> data);
	void Update() override;
	void Draw() const override;

	void Commit() override;

private:

	int m_fontH = -1;
	unsigned int m_color = 0xffffff;
};

