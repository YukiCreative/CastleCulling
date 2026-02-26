#include "GroundZakoMove.h"

#include "GroundZako.h"
#include "GroundZakoIdle.h"

#include "Project/Player/Player.h"

#include "MyLibrary/Geometry/Geometry.h"

namespace
{
	const std::string kAnimName = "Armature|Walk";
	constexpr float kMoveSpeed = 0.8f;

	// 外積→回転ラジアンにするいい感じの係数
	constexpr float kRotateMult = 0.1f;
	constexpr float kRotateSpeedMax = 0.3f;

	constexpr float kIdleTransitionThrenshold = 450.0f * 450.f;

	// ラジアン
	constexpr float kRotateTransitionThreshold = 45.0f * Geometry::kDegToRad;
}

void GroundZakoMove::OnEntry()
{
	m_parent.lock()->ChangeAnimation(kAnimName, true);
}

void GroundZakoMove::OnUpdate()
{
	// いつもの
	if (m_parent.expired()) return;
	auto player = m_parent.lock()->GetPlayer();
	if (!player) return;

	const Vector3 enemyToPlayerXZ = player->GetPos().XZ() - m_parent.lock()->GetPos().XZ();
	const Vector3 enemyToPlayerXZN = enemyToPlayerXZ.GetNormalize();

	// プレイヤーの向きに向く
	// この速度は限界がある
	const Vector3 cross = m_parent.lock()->GetDirXZ().Cross(enemyToPlayerXZN);

	float rotateSpeed = cross.y;
	// 回転速度
	if (fabsf(cross.y) > kRotateSpeedMax)
	{
		if (cross.y < 0)
		{
			rotateSpeed = -kRotateSpeedMax;
		}
		else
		{
			rotateSpeed = kRotateSpeedMax;
		}
	}

	// プレイヤーと一定以上の向きの差が出たとき
	// 回転だけする
	float corner = Geometry::Corner(enemyToPlayerXZ, m_parent.lock()->GetDirXZ());
	if (corner > kRotateTransitionThreshold)
	{
		m_parent.lock()->RotateY(rotateSpeed * kRotateMult);
		return;
	}
	else
	{
		// 自分の向きに移動
		m_parent.lock()->AddVel(m_parent.lock()->GetDirXZ() * kMoveSpeed * TimeScale::GetInstance().GetTimeScale());
		m_parent.lock()->RotateY(rotateSpeed * kRotateMult);
	}

	// プレイヤーと一定距離に縮まったら
	// Idle状態へ
	if (enemyToPlayerXZ.SqrMagnitude() < kIdleTransitionThrenshold)
	{
		m_machine.lock()->ChangeState(std::make_shared<GroundZakoIdle>());
		return;
	}

	if (m_parent.lock()->IsTargeted())
	{
		// 速度を止めて
		m_parent.lock()->StopVel();
		// 待機に遷移
		m_machine.lock()->ChangeState(std::make_shared<GroundZakoIdle>());
		return;
	}
}

void GroundZakoMove::OnLeave()
{
}
