#pragma once

#include "MyLibrary/Utility/StateMachine.h"

class GroundElite;

class GroundEliteDeath : public StateNode<GroundElite>
{
public:

	void OnEntry() override;
	void OnUpdate() override;
	void OnLeave() override;

private:
};

