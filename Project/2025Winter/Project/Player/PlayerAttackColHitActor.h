#pragma once

#include "MyLibrary/Actor/Actor.h"

struct HitActor
{
public:

	HitActor(const float initTick, std::weak_ptr<Actor> _actor)
	{
		tick = initTick;
		actor = _actor;
	}

	// Ä‚ÑUŒ‚‚ğH‚ç‚¤‚Ü‚Å‚ÌŠÔ
	float tick;
	// ‘ÎÛ
	std::weak_ptr<Actor> actor;
};