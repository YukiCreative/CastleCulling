#pragma once

#include "MyLibrary/Utility/StateMachine.h"

class FlyingZako;

class FlyingZakoIdle : public StateNode<FlyingZako>
{
public:

	void OnEntry() override;
	void OnUpdate() override;
	void OnLeave() override;

private:

	float m_attackInterval = 0.0f;

	// ˆê’èŽžŠÔ‹ß‚Ã‚¢‚Ä‚¢‚½‚ç—£‚ê‚é
	float m_backTick = 0.0f;
};

