#include "PlayerDeath.h"

#include "Player.h"

#include "MyLibrary/Scene/SceneController.h"
#include "MyLibrary/Sound/SoundManager.h"

#include "Project/Scene/SceneGameover.h"

namespace
{
	const std::string kAnimName = "Armature|Death";
	const std::string kSound = "PlayerDeath.mp3";
}

void PlayerDeath::OnEntry()
{
	m_parent.lock()->ChangeAnimation(kAnimName, false);
	// 死亡サウンド
	SoundManager::GetInstance().Play(kSound);
}

void PlayerDeath::OnUpdate()
{
	if (m_parent.expired()) return;
		 
	if (m_parent.lock()->IsAnimEnd())
	{
		// ゲームオーバー処理
		SceneController::GetInstance().StackSceneWithFade(std::make_shared<SceneGameover>());
		return;
	}
}

void PlayerDeath::OnLeave()
{
}
