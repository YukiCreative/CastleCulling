#include "GroundZakoKnockUp.h"

#include "GroundZako.h"
#include "GroundZakoGroundDown.h"

namespace
{
	const std::string kAnimName = "Armature|KnockUp";
}

void GroundZakoKnockUp::OnEntry()
{
	m_parent.lock()->ChangeAnimation(kAnimName, false);

	// IsGroundですぐに遷移してしまうので強制的に地面から離れた判定にする
	m_parent.lock()->SetIsGround(false);

	m_parent.lock()->StartKnockUp();
}

void GroundZakoKnockUp::OnUpdate()
{
	if (m_parent.expired()) return;

	// 地面につくまで継続
	if (m_parent.lock()->IsGround())
	{
		// 地面ダウン
		m_machine.lock()->ChangeState(std::make_shared<GroundZakoGroundDown>());
		return;
	}
}

void GroundZakoKnockUp::OnLeave()
{
}
