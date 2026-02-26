#pragma once

// このゲーム独自の仕様で、Actorに追加したくない変数とかはここに
// 今はロックオンの情報を入れるクラスになってるな
class ActorAttribute
{
public:
	ActorAttribute(const bool canLockOn) :
		m_canLockOn(canLockOn)
	{
	}

	const bool CanLockOn() const { return m_canLockOn; }
	void SetCanLockOn(const bool canLockOnOrNot) { m_canLockOn = canLockOnOrNot; }

	// 派生先で好きに戻り値を作ってください
	virtual Vector3 GetLockOnOffset() { return Vector3::Zero(); }

private:

	bool m_canLockOn;
};