#include "SceneDebug.h"
#include <DxLib.h>

void SceneDebug::Init()
{
	InitScene(ToString(SceneDebug));
}

void SceneDebug::Update()
{
}

void SceneDebug::Draw() const
{
	DrawString(0,0,"デバッグシーンです", 0xffffff);
}

void SceneDebug::Entry()
{
}

void SceneDebug::Leave()
{
}
