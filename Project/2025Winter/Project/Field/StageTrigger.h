#pragma once

#include "MyLibrary/Actor/Actor.h"
#include <functional>
#include <unordered_map>
#include <string>

class Model;
struct StageTriggerData;

class StageTrigger : public Actor
{
public:
	StageTrigger();

	void Init(std::unordered_map<std::string, std::function<void()>> events, const StageTriggerData& status);

	void Update() override;
	void Draw() const override;

	// “–‚½‚Á‚½‚Æ‚«
	void OnCollisionEnter(std::shared_ptr<Actor> other) override;
	// 2ƒtƒŒ[ƒ€–ÚˆÈ~
	void OnCollisionStay(std::shared_ptr<Actor> other) override;

	void CommitMove() override;

private:

	std::shared_ptr<Model> m_model;

	std::function<void()> m_event;
};

