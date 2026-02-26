#include "FlyingZakoStun.h"

#include "FlyingZako.h"
#include "FlyingZakoGetUp.h"

namespace
{
	// とりあえずDownのアニメーションの最後のポーズで止める
	//const std::string kAnimName = "Armature|";
}

void FlyingZakoStun::OnEntry()
{
}

void FlyingZakoStun::OnUpdate()
{
	if (m_parent.expired()) return;

	// ブレイクが終わったら起き上がる
	if (!m_parent.lock()->IsBreak())
	{
		m_machine.lock()->ChangeState(std::make_shared<FlyingZakoGetUp>());
		return;
	}
}

void FlyingZakoStun::OnLeave()
{
}
