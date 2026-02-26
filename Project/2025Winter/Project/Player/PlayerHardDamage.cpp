#include "PlayerDamage.h"

#include "MyLibrary/Core/Input.h"
#include "MyLibrary/PostEffect/PostEffectManager.h"
#include "MyLibrary/PostEffect/PostEffectVignette.h"
#include "MyLibrary/Geometry/Geometry.h"

#include "Player.h"
#include "PlayerIdle.h"
#include "PlayerDash.h"
#include "PlayerAttackState.h"
#include "PlayerDodge.h"
#include "PlayerHardDamage.h"

namespace
{
	const std::string kDownAnimName = "Armature|HardDamage";
	const std::string kGetUpAnimName = "Armature|GetUp2";

	// 入力したら立ち上がるようになるTick
	constexpr float kCanGetUpTick = 100.0f;

	// 回避先行入力
	constexpr float kDodgeBufferingTick = 80.0f;

	// 起き上がってから回避に遷移できる時間
	constexpr float kDodgeTransitionTick = 50.0f;
	// 起き上がって移動に遷移できる時間
	constexpr float kMoveTransitionTick = 60.0f;

	// 操作せずに寝たままでいられる時間
	constexpr float kGetUpTick = 200.0f;
}

void PlayerHardDamage::OnEntry()
{
	// 倒れアニメーション
	m_parent.lock()->ChangeAnimation(kDownAnimName, false);

	// 無敵
	// ここで設定するのは最大無敵時間
	m_parent.lock()->SetInvincibleTick(kGetUpTick);

	// ビネットのポストエフェクトを出す
	m_vignette = std::make_shared<PostEffectVignette>();
	m_vignette->Init();
	m_vignette->SetColor({ 255.0f, 0.0f, 0.0f });
	PostEffectManager::GetInstance().AddPostEffect(m_vignette);
}

void PlayerHardDamage::OnUpdate()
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
		// 最小化
		m_vignette->SetSize(0.0f);
	}

	// 入力があったら起き上がりモーションに
	const bool isPassedTick = m_tick > kCanGetUpTick;
	const bool isInput = player->IsMove() || m_parent.lock()->IsTrigger("Dodge");
	const bool isDownAnim = player->CheckAnimation(kDownAnimName);
	if (isPassedTick && isInput && isDownAnim)
	{
		player->ChangeAnimation(kGetUpAnimName, false);
		// 無敵を消す
		player->EndInvincible();
	}

	// 倒れた状態が終わって、一定時間たったら
	// 強制的に起き上がりアニメーション
	if (player->IsAnimEnd() && player->CheckAnimation(kDownAnimName))
	{
		if (m_tick > kGetUpTick)
		{
			player->ChangeAnimation(kGetUpAnimName, false);
			// 無敵判定を消す
			player->EndInvincible();
		}
	}

	// 起き上がっているなら起き上がってからの時間を測る
	// 回避遷移に必要
	if (player->CheckAnimation(kGetUpAnimName))
	{
		m_getUpTimer += TimeScale::GetInstance().GetTimeScale();
	}

	// 回避先行入力
	if (m_tick > kDodgeBufferingTick)
	{
		m_dodgeBuffer |= m_parent.lock()->IsTrigger("Dodge");
	}

	// 起き上がり一定時間後に回避入力があったら回避
	if (m_getUpTimer > kDodgeTransitionTick)
	{
		if (m_dodgeBuffer)
		{
			m_machine.lock()->ChangeState(std::make_shared<PlayerDodge>());
			return;
		}
	}

	// 起き上がり一定時間後に移動入力があったら移動
	if (m_getUpTimer > kMoveTransitionTick)
	{
		if (player->IsMove())
		{
			m_machine.lock()->ChangeState(std::make_shared<PlayerDash>());
			return;
		}
	}

	// 起き上がり終わったらIdleへ
	if (player->IsAnimEnd() && player->CheckAnimation(kGetUpAnimName))
	{
		// 動いていたらそのままmoveへ
		if (player->IsMove())
		{
			m_machine.lock()->ChangeState(std::make_shared<PlayerDash>());
			return;
		}

		m_machine.lock()->ChangeState(std::make_shared<PlayerIdle>());
		return;
	}
}

void PlayerHardDamage::OnLeave()
{
	if (m_parent.expired()) return;

	// 念のため無敵判定を消す
	m_parent.lock()->EndInvincible();

	// ビネット削除
	PostEffectManager::GetInstance().RemoveEffect(m_vignette);
}
