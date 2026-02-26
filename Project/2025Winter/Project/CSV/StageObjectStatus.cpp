#include "StageObjectStatus.h"

StageObjectStatus::StageObjectStatus(std::vector<std::string>& baseData)
{
	// イテレータで記述
	auto it = baseData.begin();
	kind = *it;
	++it;
	pos.x = stof(*it);
	++it;
	pos.y = stof(*it);
	++it;
	pos.z = stof(*it);
	++it;
	euler.x = stof(*it);
	++it;
	euler.y = stof(*it);
	++it;
	euler.z = stof(*it);
	++it;
	scale.x = stof(*it);
	++it;
	scale.y = stof(*it);
	++it;
	scale.z = stof(*it);
	++it;
	path = *it;
}
