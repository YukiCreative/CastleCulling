#pragma once
#include "MyLibrary/Actor/Actor.h"
#include "MyLibrary/Geometry/Transform.h"

class Model;
class BattleManager;

class BattleTrigger : public Actor
{
public:
	BattleTrigger();

	void Init(const int battleNum, const Transform& status, std::weak_ptr<BattleManager> battle);

	void Update() override;
	void Draw() const override;

	void OnCollisionEnter(std::shared_ptr<Actor> other) override;

	void CommitMove() override;

private:

	int m_battleNum = -1;
	std::shared_ptr<Model> m_model;
	std::weak_ptr<BattleManager> m_battleManager;
};

