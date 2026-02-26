#pragma once
#include <memory>

class Canvas;

// Canvasに入れて任意の操作を実行する
class CanvasBehavior abstract
{
public:

	// このタイミングでUIを取得する
	virtual void Init(std::weak_ptr<Canvas> canvas) abstract;

	virtual void Update() abstract;

private:

};

