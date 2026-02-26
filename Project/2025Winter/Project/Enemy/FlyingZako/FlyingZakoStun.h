#pragma once
#include "MyLibrary/Utility/StateMachine.h"

class FlyingZako;

class FlyingZakoStun : public StateNode<FlyingZako>
{
public:

	void OnEntry() override;
	void OnUpdate() override;
	void OnLeave() override;

private:



};

