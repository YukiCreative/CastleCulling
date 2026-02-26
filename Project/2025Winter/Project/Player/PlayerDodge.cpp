#include "PlayerDodge.h"
#include "Player.h"

#include "MyLibrary/Core/Input.h"
#include "MyLibrary/Camera/Camera.h"
#include "MyLibrary/Sound/SoundManager.h"

#include "PlayerIdle.h"
#include "PlayerJustDodge.h"
#include "PlayerDash.h"
#include "PlayerAttackState.h"

namespace
{
	const std::string kAnimName = "Armature|RollingDodge";
	const std::string kAttackName = "Ground1";

	constexpr float kDodgeMoveDuration = 15.0f;
	constexpr float kInvincibleTick = 10.0f;
	constexpr float kJustTick = 7.0f;

	constexpr float kMoveSpeed = 5.0f;

	constexpr float kTypeAheadTick = 15.0f;
	constexpr float kDodgeTransitionTick = 35.0f;
	constexpr float kMoveTransitionTick = 30.0f;
	constexpr float kAttackTransitionTick = 40.0f;

	constexpr float kSlowDownTick = 5.0f;

	const std::string kSound = "Dodge.wav";
}

PlayerDodge::PlayerDodge(const int num)
{
	m_continueNum = num;
}

void PlayerDodge::OnEntry()
{
	// 最初に入力している方向に向きながら移動
	const Vector2 inputDir = Input::GetInstance().GetLeftInputAxis();
	const Vector3 correctedDir = m_parent.lock()->GetCamera().lock()->RotateVecToCameraDirXZ({ inputDir.x, 0.0f, -inputDir.y }, Vector3::Foward());
	m_parent.lock()->RotateVecXZ(correctedDir);

	// アニメーション変更
	m_parent.lock()->ChangeAnimation(kAnimName, false);

	// 無敵化
	m_parent.lock()->SetInvincibleTick(kInvincibleTick);
	SoundManager::GetInstance().Play(kSound, 10000);
}

void PlayerDodge::OnUpdate()
{
	if (m_parent.expired()) return;

	// ジャスト回避
	if (m_parent.lock()->IsHitEnemyAttack() && m_tick < kJustTick)
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerJustDodge>());
		return;
	}

	if (m_parent.lock()->IsAnimEnd())
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerIdle>());
		return;
	}
	
	// 回避先行入力
	if (m_tick > kTypeAheadTick && m_parent.lock()->IsTrigger("Dodge"))
	{
		m_isTypeAheadDodge = true;
	}

	// 連続して入力すると回避が遅くなる
	if (m_tick > kDodgeTransitionTick + kSlowDownTick * m_continueNum && m_isTypeAheadDodge)
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerDodge>(m_continueNum + 1));
		return;
	}

	// 移動
	if (m_tick > kMoveTransitionTick + kSlowDownTick && m_parent.lock()->IsMove())
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerDash>());
		return;
	}

	// 力加える
	if (m_tick < kDodgeMoveDuration)
	{
		// プレイヤーの向きに前進
		m_parent.lock()->AddVel(m_parent.lock()->GetDirXZ() * kMoveSpeed * TimeScale::GetInstance().GetTimeScale());
	}

	// 攻撃先行入力
	if (m_tick > kTypeAheadTick && m_parent.lock()->IsTrigger("Attack"))
	{
		m_isTypeAheadAttack = true;
	}

	// 攻撃
	if (m_tick > kAttackTransitionTick && m_isTypeAheadAttack)
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerAttackState>(kAttackName));
		return;
	}
}

void PlayerDodge::OnLeave()
{
}
