#pragma once

#include <list>
#include <memory>

class PostEffect;

// ポストエフェクトを管理したい
class PostEffectManager
{
private:

	PostEffectManager();
	PostEffectManager(const PostEffectManager&) = delete;
	void operator=(const PostEffectManager&) = delete;

public:
	~PostEffectManager();

	static PostEffectManager& GetInstance();

	void Init();
	void Update();
	void Draw() const;

	void AddPostEffect(std::shared_ptr<PostEffect> addEffect);
	void RemoveEffect(std::shared_ptr<PostEffect> removeEffect);

	// 全部消す
	void ClearEffect();

private:

	std::list<std::shared_ptr<PostEffect>> m_effects;

	// ポストエフェクトを描画した後にこのRTに出力されるので、そこからさらにポストエフェクトを掛けられる
	int m_rt = -1;

};

