#include "PlayerSpecialPoint.h"

namespace
{
	constexpr float kDecreaseSpeed = 0.01f;
}

float PlayerSpecialPoint::GetRatio() const
{
	return m_specialPoint.GetRatio();
}

bool PlayerSpecialPoint::IsMax() const
{
	return m_specialPoint.IsMax();
}

void PlayerSpecialPoint::AddSP(const float amount)
{
	m_specialPoint += amount;
}

void PlayerSpecialPoint::UpdateSpecialPoint()
{
	// ŠÔ‚É‚æ‚éŒ¸Š

	// ‚Æ‚è‚ ‚¦‚¸ˆê’è‚Å
	m_specialPoint -= kDecreaseSpeed;
}

void PlayerSpecialPoint::Clear()
{
	m_specialPoint.SetMin();
}
