#pragma once

#include "MyLibrary/Utility/StateMachine.h"

class GroundElite;

class GroundEliteDamage : public StateNode<GroundElite>
{
public:

	void OnEntry() override;
	void OnUpdate() override;
	void OnLeave() override;

private:
};

