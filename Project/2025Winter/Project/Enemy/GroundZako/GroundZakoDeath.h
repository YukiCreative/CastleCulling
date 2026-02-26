#pragma once
#include "MyLibrary/Utility/StateMachine.h"

class GroundZako;

// Ž€–S
class GroundZakoDeath : public StateNode<GroundZako>
{
public:

	void OnEntry() override;
	void OnUpdate() override;
	void OnLeave() override;

private:



};

