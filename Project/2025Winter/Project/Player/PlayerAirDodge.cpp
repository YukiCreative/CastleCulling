#include "PlayerAirDodge.h"

#include "MyLibrary/Physics/Rigid.h"
#include "MyLibrary/Core/Input.h"
#include "MyLibrary/Camera/Camera.h"
#include "MyLibrary/Camera/CameraController.h"

#include "Player.h"
#include "PlayerFall.h"

namespace
{
	const std::string kAnimName = "Armature|AirDodge";
	constexpr float kStartMoveTick = 8.0f;
	constexpr float kMoveDuration = 20.0f;
	constexpr float kMoveSpeed = 5.0f;
	constexpr float kStartInvincibleTick = 3.0f;
	constexpr float kInvincibleTick = 10.0f;
	// ジャスト回避時無敵時間延長
	constexpr float kJustDodgeInvincibleTick = 20.0f;
}

void PlayerAirDodge::OnEntry()
{
	// 空中回避しました
	m_parent.lock()->AirDodged();

	// いつものアニメーション変更
	m_parent.lock()->ChangeAnimation(kAnimName, false);

	// 入力の向きにプレイヤー回転
	Vector2 inputAxis = Input::GetInstance().GetLeftInputAxis();
	auto camera = m_parent.lock()->GetCamera().lock();
	Vector3 axisConvCameraMat = camera->RotateVecToCameraDirXZ({inputAxis.x, 0.0f, -inputAxis.y}, Vector3::Foward());
	m_parent.lock()->RotateVecXZ(axisConvCameraMat);

	// 無敵発生イベント
	auto invincibleEvent = std::make_shared<StateEvent<Player>>();
	invincibleEvent->AddCondition([&]() { return m_tick > kStartInvincibleTick; }, ConditionType::OR);
	invincibleEvent->SetEvent([&]() { m_parent.lock()->SetInvincibleTick(kInvincibleTick); });
	AddEvent(invincibleEvent);

	// ジャスト回避イベント
	auto justDodge = std::make_shared<StateEvent<Player>>();
	justDodge->AddCondition([&]() {return m_tick > kStartInvincibleTick; }, ConditionType::AND);
	justDodge->AddCondition([&]() {return m_tick < kStartInvincibleTick + kInvincibleTick; }, ConditionType::AND);
	justDodge->AddCondition([&]() {return m_parent.lock()->IsHitEnemyAttack(); }, ConditionType::AND);
	justDodge->SetEvent([&]()
		{
			// TODO:エフェクト再生
			// スローモーション
			TimeScale::GetInstance().SetTimeScale(0.1f);

			// ジャスト回避しました
			m_isJustDodge = true;

			// 無敵延長
			m_parent.lock()->SetInvincibleTick(kJustDodgeInvincibleTick);

			// スローモーション解除イベントを設定
			auto cancelSlow = std::make_shared<StateEvent<Player>>();
			cancelSlow->AddCondition([&]() { return m_slowTimer >= 10; }, ConditionType::OR);
			cancelSlow->SetEvent([&]() {TimeScale::GetInstance().SetTimeScale(1.0f); });
			AddEvent(cancelSlow);
		});
	AddEvent(justDodge);
}

void PlayerAirDodge::OnUpdate()
{
	// 常に上下速度を0に
	m_parent.lock()->GetRigid().StopY();

	// 一定フレームから力を加え始める
	if (m_tick > kStartMoveTick && m_tick < kStartMoveTick + kMoveDuration)
	{
		m_parent.lock()->AddVel(m_parent.lock()->GetDirXZ() * kMoveSpeed * TimeScale::GetInstance().GetTimeScale());
	}

	// アニメーション終わればFallへ
	if (m_parent.lock()->IsAnimEnd())
	{
		m_machine.lock()->ChangeState(std::make_shared<PlayerFall>());
		return;
	}

	// ジャスト回避成功時のタイマー
	if (m_isJustDodge)
	{
		++m_slowTimer;
	}
}

void PlayerAirDodge::OnLeave()
{
	// 念のため無敵時間解除
	m_parent.lock()->EndInvincible();
}
