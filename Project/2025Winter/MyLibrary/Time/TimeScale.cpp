#include "TimeScale.h"

TimeScale::TimeScale()
{
}

TimeScale& TimeScale::GetInstance()
{
	static TimeScale instance;
	return instance;
}

void TimeScale::SetTimeScale(const float scale, const int priority)
{
	// —Dæ“x‚ªÝ’è’lˆÈã‚Å‚È‚¯‚ê‚Î–³Ž‹
	if (m_nowPriority > priority) return;

	m_timeScale = std::max(scale, kMinTimeScale);
	m_nowPriority = priority;
}

void TimeScale::ResetTimeScale()
{
	m_timeScale = 1.0f;
	m_nowPriority = 0;
}
