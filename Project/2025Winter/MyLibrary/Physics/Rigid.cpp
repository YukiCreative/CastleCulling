#include "Rigid.h"
#include <algorithm>
#include "MyLibrary/Time/TimeScale.h"
#include "MyLibrary/Geometry/Geometry.h"

namespace
{
	constexpr float kDontMoveThreshold = 0.0001f;
}

Rigid::Rigid() :
	m_vel(),
	m_drag(),
	m_useGravity(true)
{
}

void Rigid::Init(const Vector2& drag)
{
	m_drag = drag;
	m_defaultDrag = drag;
}

const Vector3 Rigid::Update()
{
	auto timeScale = TimeScale::GetInstance().GetTimeScale();

	// タイムスケールが0の時に速度が消えるバグを回避している
	if (timeScale <= Geometry::kEpsilon)
	{
		m_provisionalVel = Vector3::Zero();
		return Vector3::Zero();
	}
	else
	{
		m_vel += m_provisionalVel;
		m_provisionalVel = Vector3::Zero();
	}

	// バグってます
	const float dragH = 1.0f - powf(1.0f - m_drag.x, timeScale);
	const float dragV = 1.0f - powf(1.0f - m_drag.y, timeScale);

	m_vel.x -= m_vel.x * dragH;
	m_vel.z -= m_vel.z * dragH;

	m_vel.y -= m_vel.y * dragV;

	Vector3 result = m_vel * timeScale;

	return result;
}

void Rigid::AddVel(const Vector3& addVel)
{
	m_provisionalVel += addVel;
}

void Rigid::Stop()
{
	m_vel = Vector3::Zero();
}

const Vector3 Rigid::GetVel() const
{
	return (m_vel + m_provisionalVel) * TimeScale::GetInstance().GetTimeScale();
}

const Vector3 Rigid::GetVelNoTimeScale() const
{
	return m_vel + m_provisionalVel;
}

const bool Rigid::IsStop() const
{
	// 止まっているかどうか
	// 完全に0にはならないので、遊びを設ける
	return fabsf(m_vel.x) < kDontMoveThreshold &&
		   fabsf(m_vel.y) < kDontMoveThreshold &&
		   fabsf(m_vel.z) < kDontMoveThreshold;
}

void Rigid::SetVel(const Vector3& setVel)
{
	m_vel = setVel;
	m_provisionalVel = Vector3::Zero();
}

void Rigid::MultVel(const float t)
{
	m_vel *= t;
}

void Rigid::StopY()
{
	m_vel.y = 0;
}