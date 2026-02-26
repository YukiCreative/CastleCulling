#pragma once

#include "MyLibrary/Actor/AttackCol.h"

class GroundZako;

class GroundZakoAttackCol : public AttackCol, public std::enable_shared_from_this<GroundZakoAttackCol>
{
public:

	GroundZakoAttackCol();

	void Init(std::weak_ptr<GroundZako> parent);
	void Update() override;
	void Draw() const override;

	void CommitMove() override;

	void OnCollisionEnter(std::shared_ptr<Actor> actor) override;

private:

	std::weak_ptr<GroundZako> m_parent;
	float m_time = 0.0f;

};

