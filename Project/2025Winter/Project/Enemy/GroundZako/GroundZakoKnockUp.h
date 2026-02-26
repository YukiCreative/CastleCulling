#pragma once

#include "MyLibrary/Utility/StateMachine.h"

#include <string>

class GroundZako;

// ‘Å‚¿‚ ‚ª‚è
class GroundZakoKnockUp : public StateNode<GroundZako>
{
public:

	void OnEntry() override;
	void OnUpdate() override;
	void OnLeave() override;

private:



};