#pragma once
#include "Collidable.h"

// 物理なし当たり判定もなし
class NoCollidable : public Collidable
{
public:
	NoCollidable();

	// ここで禁止しても基底クラスにアップキャストされてると効果がないことが判明
	void Init(std::shared_ptr<Collider3D> col, std::shared_ptr<Rigid> rigid) = delete;
private:
};

