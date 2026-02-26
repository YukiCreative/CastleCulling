#include "StageTriggerData.h"

#include <cassert>

namespace
{
	constexpr int kItemNum = 10;
}

StageTriggerData::StageTriggerData(const std::vector<std::string>& base)
{
	// •ÏŠ·

	// —v‘f‚ª‡‚í‚È‚©‚Á‚½‚çƒGƒ‰[
	assert(base.size() == kItemNum && "—v‘f”‚ª‡’v‚µ‚È‚©‚Á‚½");

	pos.x = stof(base[0]);
	pos.y = stof(base[1]);
	pos.z = stof(base[2]);

	rotate.x = stof(base[3]);
	rotate.y = stof(base[4]);
	rotate.z = stof(base[5]);

	scale.x = stof(base[6]);
	scale.y = stof(base[7]);
	scale.z = stof(base[8]);

	eventName = base[9];
}
