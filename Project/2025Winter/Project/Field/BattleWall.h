#pragma once
#include "MyLibrary/Actor/Actor.h"

class Model;
struct BattleObjectStatus;
class EffekseerEffect;

// í“¬‚·‚é‚Æ‚«‚Éo‚Ä‚­‚é•Ç
class BattleWall : public Actor
{
public:
	BattleWall();

	void Init(const BattleObjectStatus& status);
	void Update() override;
	void Draw() const override;

	void CommitMove() override;

	void DeleteWall();

private:

	std::shared_ptr<Model> m_model;
	std::weak_ptr<EffekseerEffect> m_wallEffect;

};

