#include "GroundZakoIdle.h"

#include "GroundZako.h"
#include "GroundZakoMove.h"
#include "GroundZakoAttack.h"

#include "Project/Player/Player.h"

#include "MyLibrary/Geometry/Geometry.h"

namespace
{
	const std::string kAnimName = "Armature|Idle";
	const std::string kRotateAnim = "Armature|Walk";

	constexpr float kMoveThreshold = 500.0f * 500.0f;

	// ‰ñ“]‚µ‚Ä‚é‚©‚µ‚Ä‚È‚¢‚©‚ÌƒAƒjƒ[ƒVƒ‡ƒ“‚Ì”»’f‚ÉŽg‚¤
	constexpr float kRotateAnimThreshold = 0.01f;

	// ŠOÏ‚ð‰ñ“]‚ÉŽg‚¤‚Æ‚«‚Ì‚¢‚¢Š´‚¶‚ÌŒW”
	constexpr float kRotateMult = 0.1f;

	// ƒ‰ƒWƒAƒ“
	// Move‚Ìè‡’l‚Æ‚Íˆá‚¤
	constexpr float kRotateTransitionThreshold = 60.0f * Geometry::kDegToRad;
}

void GroundZakoIdle::OnEntry()
{
	if (m_parent.expired()) return;

	// UŒ‚ŠÔŠu‚ðÝ’è
	m_attackInterval = m_parent.lock()->GetAttackInterval();

	m_parent.lock()->ChangeAnimation(kAnimName, false);
}

void GroundZakoIdle::OnUpdate()
{
	if (m_parent.expired()) return;
	auto player = m_parent.lock()->GetPlayer();
	if (!player) return;

	// ƒvƒŒƒCƒ„[‚Æˆê’è‚Ì‹——£—£‚ê‚½‚çˆÚ“®
	if (!m_parent.lock()->IsTargeted() && (player->GetPos().XZ() - m_parent.lock()->GetPos().XZ()).SqrMagnitude() > kMoveThreshold)
	{
		m_machine.lock()->ChangeState(std::make_shared<GroundZakoMove>());
		return;
	}

	const Vector3 enemyToPlayerXZ = player->GetPos().XZ() - m_parent.lock()->GetPos().XZ();
	const Vector3 enemyToPlayerXZN = enemyToPlayerXZ.GetNormalize();
	const Vector3 cross = m_parent.lock()->GetDirXZ().Cross(enemyToPlayerXZN);
	const float rotateSpeed = cross.y * kRotateMult;
	// ‰ñ“]
	m_parent.lock()->RotateY(rotateSpeed);

	// ‰ñ“]‚µ‚½‚È‚ç‘«“¥‚Ý
	// ‚µ‚Ä‚È‚¢‚È‚ç‘Ò‹@
	if (fabsf(rotateSpeed) > kRotateAnimThreshold)
	{
		m_parent.lock()->ChangeAnimNotOverwrite(kRotateAnim, true);
	}
	else
	{
		m_parent.lock()->ChangeAnimNotOverwrite(kAnimName, true);
	}

	// ‚±‚Ìó‘Ô‚É‘JˆÚ‚µ‚½ŽžŒˆ‚ß‚½ƒ‰ƒ“ƒ_ƒ€‚ÈŽžŠÔŒo‰ß‚µ‚½‚çUŒ‚
	if (m_tick > m_attackInterval)
	{
		m_machine.lock()->ChangeState(std::make_shared<GroundZakoAttack>());
		return;
	}
}

void GroundZakoIdle::OnLeave()
{
}
