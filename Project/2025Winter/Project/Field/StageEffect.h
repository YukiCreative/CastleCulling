#pragma once
#include "MyLibrary/Actor/Actor.h"
#include "Project/GameManagement/StageLoader.h"

class EffekseerEffect;

// 背景として置かれるエフェクト
// かがり火の炎とか
class StageEffect : public Actor
{
public:
	StageEffect();
	~StageEffect();

	void Init(const StageObjectStatus& effectName);
	void Update() override;
	void Draw() const override;

	void CommitMove() override;

	// エフェクトを消してこのインスタンスも消える
	void Kill();

private:

	std::weak_ptr<EffekseerEffect> m_effect;

};

