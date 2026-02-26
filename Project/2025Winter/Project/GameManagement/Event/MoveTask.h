#pragma once
#include "EventTaskBase.h"

class Actor;

class MoveTask : public EventTaskBase
{
public:

	MoveTask(std::shared_ptr<EventBehavior> status);

	void SetActor(std::weak_ptr<Actor> actor) { m_actor = actor; }

	void Update() override;

private:

	std::weak_ptr<Actor> m_actor;
};

