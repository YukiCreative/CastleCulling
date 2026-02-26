#pragma once

#include "MyLibrary/Utility/StateMachine.h"

#include <string>

class GroundZako;

// ‘å‚Ð‚é‚Ý
class GroundZakoStun : public StateNode<GroundZako>
{
public:

	void OnEntry() override;
	void OnUpdate() override;
	void OnLeave() override;

private:



};