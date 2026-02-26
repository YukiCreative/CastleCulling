#include "MoveTask.h"
#include "MyLibrary/Actor/Actor.h"

MoveTask::MoveTask(std::shared_ptr<EventBehavior> status) :
	EventTaskBase(status)
{
}

void MoveTask::Update()
{
	++m_frame;

	if (m_actor.expired()) return;

	// Durationかけてイージング
	float time = static_cast<float>(m_frame) / static_cast<float>(m_status->durationFrame);

	// Actorの位置を少しづつ移動させる
	m_actor.lock()->SetPos(m_status->pos1.Lerp(m_status->pos2, time));
}
