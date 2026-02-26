#include "PlayerLanding.h"

#include "Player.h"
#include "PlayerDash.h"
#include "PlayerIdle.h"
#include "PlayerJump.h"
#include "PlayerDodge.h"
#include "PlayerAttackState.h"

#include "MyLibrary/Core/Input.h"
#include "MyLibrary/Sound/SoundManager.h"

namespace
{
	const std::string kAnimName = "Armature|Landing";
	// 移動可能になるTick
	constexpr float kCanMoveTick = 10.0f;
	// ジャンプの先行入力Tick
	constexpr float kStartBufferingTickJump = 0.0f;
	// ジャンプ可能Tick
	constexpr float kCanJumpTick = 5.0f;
	// 回避の先行入力
	constexpr float kStartBufferingTickDodge = 5.0f;
	// 回避遷移Tick
	constexpr float kDodgeTransitionTick = 15.0f;
	const std::string kSound = "Walk.wav";
}

void PlayerLanding::OnEntry()
{
	if (m_parent.expired()) return;

	// 移動遷移
	auto move = std::make_shared<StateEvent<Player>>();
	move->AddCondition([&]() {return m_tick > kCanMoveTick; }, ConditionType::AND);
	move->AddCondition([&]() {return m_parent.lock()->IsMove(); }, ConditionType::AND);
	move->SetEvent([&](){m_machine.lock()->ChangeState(std::make_shared<PlayerDash>()); });
	AddEvent(move);

	// ジャンプ先行入力イベント
	auto jumpBuffer = std::make_shared<StateEvent<Player>>();
	jumpBuffer->AddCondition([&]() {return m_tick > kStartBufferingTickJump; }, ConditionType::AND);
	jumpBuffer->AddCondition([&]() {return m_parent.lock()->IsTrigger("Jump"); }, ConditionType::AND);
	jumpBuffer->SetEvent([&]() { m_isBufferJump = true; });
	AddEvent(jumpBuffer);

	// ジャンプ遷移
	auto jump = std::make_shared<StateEvent<Player>>();
	jump->AddCondition([&]() {return m_tick > kCanJumpTick; }, ConditionType::AND);
	jump->AddCondition([&]() {return m_isBufferJump; }, ConditionType::AND);
	jump->SetEvent([&]() {m_machine.lock()->ChangeState(std::make_shared<PlayerJump>()); });
	AddEvent(jump);

	// 回避先行入力イベント
	auto dodgeBuffer = std::make_shared<StateEvent<Player>>();
	dodgeBuffer->AddCondition([&]() {return m_tick > kStartBufferingTickDodge; }, ConditionType::AND);
	dodgeBuffer->AddCondition([&]() {return m_parent.lock()->IsTrigger("Dodge"); }, ConditionType::AND);
	dodgeBuffer->SetEvent([&]() { m_isBufferDodge = true; });
	AddEvent(dodgeBuffer);

	// 回避遷移
	auto dodge = std::make_shared<StateEvent<Player>>();
	dodge->AddCondition([&]() {return m_tick > kDodgeTransitionTick; }, ConditionType::AND);
	dodge->AddCondition([&]() {return m_isBufferDodge; }, ConditionType::AND);
	dodge->SetEvent([&]() {m_machine.lock()->ChangeState(std::make_shared<PlayerDodge>()); });
	AddEvent(dodge);

	// アニメーション
	m_parent.lock()->ChangeAnimation(kAnimName, false);
	// 音
	SoundManager::GetInstance().Play(kSound, 10000);
}

void PlayerLanding::OnUpdate()
{
	if (m_parent.expired()) return;

	// イベント登録めんどくさいしTick関係ないからここに書く

	if (m_parent.lock()->IsAnimEnd())
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerIdle>());
		return;
	}

	if (m_parent.lock()->IsTrigger("Attack"))
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerAttackState>("Ground1"));
		return;
	}

	// 打ち上げ派生
	if (m_parent.lock()->IsSkillAttack())
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerAttackState>());
		return;
	}
}

void PlayerLanding::OnLeave()
{
}
