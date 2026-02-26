#include "SceneGameover.h"

#include "MyLibrary/Core/Input.h"
#include "MyLibrary/Scene/SceneController.h"
#include "MyLibrary/Sound/Music.h"

#include "Project//Scene/SceneTitle.h"

#include <DxLib.h>

namespace
{
	const std::string kBGM = "Data/BGM/Gameover.wav";
}

void SceneGameover::Init()
{
	InitScene(ToString(SceneGameover));
}

void SceneGameover::Entry()
{
	// ‰¹Šy•Ï‚¦‚é
	Music::GetInstance().Play(kBGM);
}

void SceneGameover::Update()
{
	if (Input::GetInstance().IsTrigger("Submit"))
	{
		SceneController::GetInstance().ResetSceneWithFade(std::make_shared<SceneTitle>());
		return;
	}
}

void SceneGameover::Leave()
{
}

void SceneGameover::Draw() const
{
#if _DEBUG
	DrawString(0, 0, "Gameover‚Å‚·", 0xffffff);
#endif
}
