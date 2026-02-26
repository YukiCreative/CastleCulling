#pragma once
#include "MyLibrary/Actor/AttackCol.h"

class FlyingZako;
class EffekseerEffect;

class FlyingZakoAttackCol : public AttackCol, public std::enable_shared_from_this<FlyingZakoAttackCol>
{
public:

	FlyingZakoAttackCol();

	void Init(std::weak_ptr<FlyingZako> parent);
	void Update() override;
	void Draw() const override;

	void CommitMove() override;

	void OnCollisionEnter(std::shared_ptr<Actor> actor) override;

private:

	std::weak_ptr<FlyingZako> m_parent;
	float m_time = 0.0f;
	std::weak_ptr<EffekseerEffect> m_effect;
};

