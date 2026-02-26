#pragma once

#include "MyLibrary/Actor/Actor.h"

class AnimationModel;
class Model;

// イベントシーン用の無駄な機能のないプレイヤー
class EventScenePlayer : public Actor, public std::enable_shared_from_this<EventScenePlayer>
{
public:

	EventScenePlayer();

	void Init();
	void Update() override;
	void Draw() const override;

	void CommitMove() override;

	void ChangeAnimation(const std::string& animName, const bool isLoop) override;

	// デフォルトアニメーションを設定
	void SetDefaultAnimation(const std::string& animName) { m_defaultAnimationName = animName; }

private:

	std::shared_ptr<AnimationModel> m_model;
	std::shared_ptr<Model> m_sword;
	// ループなしのアニメーションが終わったときに流すアニメーション
	std::string m_defaultAnimationName;
	// ループなしのアニメーションが終わったときにデフォルトのアニメーションを続けて流すかどうか
	bool m_isPlayDafaultAnimation = true;
};

