#include "UIStatus.h"

UIStatus::UIStatus(const std::vector<std::string>& base)
{
	// ƒf[ƒ^‚ğ‘ã“ü
	name = base[0];
	kind = base[1];
	pos = Vector2{ stof(base[2]),stof(base[3]) };
	scale = stof(base[4]);
	transitionID[0] = base[5];
	transitionID[1] = base[6];
	transitionID[2] = base[7];
	transitionID[3] = base[8];
	eventID = base[9];
	imgName = base[10];
}
