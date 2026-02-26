#include "PlayerSpecialAttack.h"

#include "Player.h"
#include "PlayerIdle.h"

#include "MyLibrary/CSV/CSVLoader.h"
#include "MyLibrary/Sound/SoundManager.h"

#include "Project//CSV/PlayerAttackData.h"

namespace
{
	const std::string kGroundAttackName = "GroundSpecialAttack";
	const std::string kAirAttackName = "AirSpecialAttack";
	const std::string kStartSound = "SpecialAttackStart.mp3";

	constexpr float kInvincibleTick = 170.0f;
}

void PlayerSpecialAttack::OnEntry()
{
	if (m_parent.lock()->IsGround())
	{
		// 地上必殺技
		m_attackData = std::make_shared<PlayerAttackData>(m_parent.lock()->GetAttackBaseData(), kGroundAttackName);
	}
	else
	{
		// 空中必殺技
		m_attackData = std::make_shared<PlayerAttackData>(m_parent.lock()->GetAttackBaseData(), kGroundAttackName);
	}

	// アニメーション実行
	m_parent.lock()->ChangeAnimation(m_attackData->m_animName, false);

	// イベント初期化
	InitEvent();

	SoundManager::GetInstance().Play(kStartSound);

	// 無敵化
	m_parent.lock()->SetInvincibleTick(kInvincibleTick);
}

void PlayerSpecialAttack::OnUpdate()
{
	// アニメーション終わったらIdle
	if (m_parent.lock()->IsAnimEnd())
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerIdle>());
		return;
	}
}

void PlayerSpecialAttack::OnLeave()
{
}

void PlayerSpecialAttack::InitEvent()
{
	// 攻撃判定
	auto attackStart = std::make_shared<StateEvent<Player>>();
	attackStart->AddCondition([&]() {return m_tick > m_attackData->m_startAttackFrame; }, ConditionType::OR);
	attackStart->SetEvent([&]() { m_parent.lock()->GenerateSpecialAttackCol(m_attackData->GetSpecialAttackParam()); });
	AddEvent(attackStart);
}