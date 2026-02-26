#pragma once
#include "SelectableUI.h"

// ‘I‚×‚ÄA‰Ÿ‚¹‚éUI
class PressableUI abstract : public SelectableUI
{
public:
	PressableUI();

	virtual void OnPress() abstract;
};