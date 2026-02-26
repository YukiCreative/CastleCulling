#include "PlayerDamage.h"

#include "MyLibrary/Core/Input.h"
#include "MyLibrary/PostEffect/PostEffectVignette.h"
#include "MyLibrary/PostEffect/PostEffectManager.h"
#include "MyLibrary/Geometry/Geometry.h"

#include "Player.h"
#include "PlayerIdle.h"
#include "PlayerDash.h"
#include "PlayerAttackState.h"
#include "PlayerDodge.h"

namespace
{
	const std::string kAnimName = "Armature|MiddleDamage";
	const std::string kAttackName = "Ground1";

	// 移動可能になるTick
	constexpr float kMoveTransitionTick = 30.0f;

	constexpr float kMoveSpeed = 0.1f;

	// 回避
	constexpr float kDodgeBufferingTick = 20.0f;
	constexpr float kDodgeTransitionTick = 30.0f;
}

void PlayerDamage::OnEntry()
{
	// アニメーション流すだけ
	m_parent.lock()->ChangeAnimation(kAnimName, false);

	// 回避先行入力
	auto dodgeBuffer = std::make_shared<StateEvent<Player>>();
	dodgeBuffer->AddCondition([&]() { return m_tick > kDodgeBufferingTick; }, ConditionType::AND);
	dodgeBuffer->AddCondition([&]() { return Input::GetInstance().IsTrigger("Dodge"); }, ConditionType::AND);
	dodgeBuffer->SetEvent([&]() { m_dodgeBuffer = true; });
	AddEvent(dodgeBuffer);

	// 回避遷移
	auto dodge = std::make_shared<StateEvent<Player>>();
	dodge->AddCondition([&]() { return m_tick > kDodgeTransitionTick; }, ConditionType::AND);
	dodge->AddCondition([&]() { return m_dodgeBuffer; }, ConditionType::AND);
	dodge->SetEvent([&]() { m_machine.lock()->ChangeState(std::make_shared<PlayerDodge>()); });
	AddEvent(dodge);

	// ビネットのポストエフェクトを出す
	m_vignette = std::make_shared<PostEffectVignette>();
	m_vignette->Init();
	m_vignette->SetColor({255.0f, 0.0f, 0.0f});
	PostEffectManager::GetInstance().AddPostEffect(m_vignette);
}

void PlayerDamage::OnUpdate()
{
	if (m_parent.expired()) return;
	auto player = m_parent.lock();

	const float vignetteTimer = m_tick * 0.2f;
	// ビネット出終わるまで
	if (vignetteTimer < Geometry::kPi)
	{
		// ビネットを出して消す
		m_vignette->SetSize(std::min(sinf(vignetteTimer) * 0.5f, 1.0f));
	}
	else
	{
		m_vignette->SetSize(0.0f);
	}

	// 何もせず放置したとき
	if (player->IsAnimEnd())
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerIdle>());
		return;
	}

	// 移動遷移
	if (m_tick > kMoveTransitionTick && player->IsMove())
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerDash>());
		return;
	}

	// 攻撃遷移
	if (m_tick > kMoveTransitionTick && m_parent.lock()->IsTrigger("Attack"))
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerAttackState>(kAttackName));
		return;
	}

	// 長押し攻撃
	if (player->IsSkillAttack())
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerAttackState>());
		return;
	}

	// 移動状態でなくとも少しだけ移動できる
	player->Move(kMoveSpeed);
}

void PlayerDamage::OnLeave()
{
	// エフェクト削除
	PostEffectManager::GetInstance().RemoveEffect(m_vignette);
}
