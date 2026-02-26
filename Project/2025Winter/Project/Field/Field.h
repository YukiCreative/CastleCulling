#pragma once
#include "MyLibrary/Actor/Actor.h"
#include "Project/GameManagement/StageLoader.h"
#include <string>

class Model;

// ステージのモデルと当たり判定をクラス化する

class Field : public Actor
{
public:
	Field();

	void Init(const StageObjectStatus& status);

	void Update() override;

	void Draw() const override;

	void CommitMove() override;

private:

	std::shared_ptr<Model> m_model;

};

