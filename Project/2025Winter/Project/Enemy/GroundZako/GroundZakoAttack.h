#pragma once

#include "MyLibrary/Utility/StateMachine.h"

class GroundZako;

class GroundZakoAttack : public StateNode<GroundZako>
{
public:

	void OnEntry() override;
	void OnUpdate() override;
	void OnLeave() override;

private:
};

