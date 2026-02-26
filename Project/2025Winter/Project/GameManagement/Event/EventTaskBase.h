#pragma once
#include <memory>
#include "EventData.h"

class EventTaskBase abstract
{
public:

	// Status‚ğ‰Šú‰»
	EventTaskBase(std::shared_ptr<EventBehavior> status) : m_status(status){}

	virtual void Update() abstract;

	bool IsEnd() const { return m_frame > m_status->durationFrame; }

protected:

	int m_frame = 0;
	std::shared_ptr<EventBehavior> m_status;
};

