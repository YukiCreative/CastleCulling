#include "Actor.h"
#include "ActorController.h"

#include "MyLibrary/Physics/Physics.h"
#include "MyLibrary/Physics/Collidable.h"
#include "MyLibrary/Physics/Collider/MeshCollider.h"
#include "MyLibrary/Camera/Camera.h"
#include "MyLibrary/Core/Input.h"

#include <DxLib.h>
#include <list>

namespace
{
}

void ActorController::Init()
{
	m_physics = std::make_shared<Physics>();
	m_physics->Init();
}

void ActorController::AddActor(std::shared_ptr<Actor> addActor)
{
	m_actors.emplace_back(addActor);
}

void ActorController::Update()
{
	std::vector<std::shared_ptr<Actor>> spawnActors;
	for (auto& actor : m_actors)
	{
		actor->CountStopFrame();
		// ‚à‚µ’âŽ~’†‚È‚çUpdate‚µ‚È‚¢
		if (!actor->IsStop())
		{
			actor->Update();
		}

		// ‰½‚©Actor‚ð¶¬‚µ‚Ä‚¢‚½‚ç
		if (actor->IsSpawnedActor())
		{
			// ‚»‚ê‚ðE‚Á‚Ä‚±‚¿‚ç‚ÌActorList‚ÅŠÇ—‚·‚é
			auto spawn = actor->GetSpawnActor();
			spawnActors.insert(spawnActors.end(), spawn.begin(), spawn.end());
			actor->ClearActorList();
		}
	}
	auto it = std::remove_if(m_actors.begin(), m_actors.end(), [](const auto& actor)
		{
			return !actor->IsAlive();
		});
	m_actors.erase(it, m_actors.end());
	// Œã‚ë‚É•t‚¯‘«‚·Œ`‚Å“o˜^
	m_actors.insert(m_actors.end(), spawnActors.begin(), spawnActors.end());

	// d—Í‚Æ‚©“–‚½‚è”»’è‚Æ‚©
	m_physics->Update(m_actors);

	// C³Œã‚ÌˆÚ“®—Ê”½‰f
	for (auto& actor : m_actors)
	{
		if (actor->IsStop()) continue;
		actor->CommitMove();
	}

	// “–‚½‚è”»’è•`‰æONFOFF
	if (Input::GetInstance().IsTrigger("DrawColRange"))
	{
		printf("“–‚½‚è”»’è‚Ì•`‰æ‚Ì—L–³‚ð•ÏX\n");
		m_isDrawColRange = !m_isDrawColRange;
	}
}

void ActorController::Draw() const
{
	for (auto& actor : m_actors)
	{
		actor->Draw();
	}

#if _DEBUG
	// “–‚½‚è”»’è‚Ì‰ÂŽ‹‰»
	if (m_isDrawColRange)
	{
		m_physics->DrawColRange(m_actors);
	}
#endif
}

void ActorController::CameraCollision(std::shared_ptr<Camera> camera)
{
	Vector3 lineStart = camera->GetTargetPos();
	Vector3 lineEnd = lineStart - camera->GetCameraDir() * camera->GetTargetDistance();

	for (auto& actor : m_actors)
	{
		// ƒƒbƒVƒ…ƒRƒ‰ƒCƒ_[ˆÈŠO‚ð’e‚­
		if (actor->GetCol().GetColKind() != ColKind3D::kPolygon) continue;

		MeshCollider& meshCol = static_cast<MeshCollider&>(actor->GetCol());

		// ƒgƒŠƒK[‚ð’e‚­
		if (meshCol.IsThrough()) continue;

		// ƒJƒƒ‰‚Ì’Ž‹“_‚©‚çƒJƒƒ‰‚ª‚¢‚é‚Í‚¸‚ÌˆÊ’u‚Ü‚Å‚Ìü•ª‚Æ“–‚½‚è”»’è‚·‚é
		auto result = MV1CollCheck_Line(meshCol.GetModelHadle(), meshCol.GetCollisionFrameIndex(), lineStart, lineEnd);

		if (!result.HitFlag) continue;

		// ¡“–‚½‚Á‚Ä‚¢‚é“_‚æ‚è‹ß‚¢“_‚ð’T‚·
		lineEnd = result.HitPosition;
	}

	// ‚±‚±‚Ü‚Å—ˆ‚½‚çˆê”Ô‹ß‚¢ƒƒbƒVƒ…‚Æ‚ÌÚ“_‚ªo‚Ä‚é‚Í‚¸
	camera->SetDistanceOffset((lineEnd - lineStart).Magnitude() / camera->GetTargetDistance());
	// ”½‰f
	camera->Commit();
}

std::vector<std::shared_ptr<Actor>> ActorController::SearchActor(std::function<bool(std::shared_ptr<Actor>)> condition) const
{
	std::vector<std::shared_ptr<Actor>> result;

	for (auto& actor : m_actors)
	{
		if (condition(actor))
		{
			result.emplace_back(actor);
		}
	}
	
	return result;
}