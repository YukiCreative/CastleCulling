#pragma once
#include "SelectableUI.h"

// ‚Ç‚±‚É‚à‘JˆÚ‚µ‚È‚¢UI
class NoSelectUI : public SelectableUI
{
public:
	NoSelectUI() : SelectableUI() {}
	~NoSelectUI(){}

	void OnSelect()   override {};
	void OnDiselect() override {};

	void Draw() const {}

	void Commit() {}

private:

	void SelectUpdate()   override {};
	void DiselectUpdate() override {};
};