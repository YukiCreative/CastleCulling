#pragma once
#include "MyLibrary/Utility/StateMachine.h"

class GroundZako;

class GroundZakoIdle : public StateNode<GroundZako>
{
public:

	void OnEntry() override;
	void OnUpdate() override;
	void OnLeave() override;

private:

	float m_attackInterval = 0.0f;

};

