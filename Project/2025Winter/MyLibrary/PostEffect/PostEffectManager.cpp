#include "PostEffectManager.h"

#include "MyLibrary/Utility/Game.h"

#include "PostEffect.h"

#include <DxLib.h>
#include <cassert>

PostEffectManager::PostEffectManager()
{
}

PostEffectManager::~PostEffectManager()
{
}

PostEffectManager& PostEffectManager::GetInstance()
{
	static PostEffectManager instance;
	return instance;
}

void PostEffectManager::Init()
{
	m_rt = MakeScreen(Game::kScreenWidth, Game::kScreenHeight, true);
}

void PostEffectManager::Update()
{
	for (auto& effect : m_effects)
	{
		// 定数バッファの更新など
		effect->Update();
	}
}

void PostEffectManager::Draw() const
{
	// 念のためrtを真っ黒にする
	FillGraph(m_rt, 0,0,0);

	// 今の描画結果をrtにコピー
	GetDrawScreenGraph(0, 0, Game::kScreenWidth, Game::kScreenHeight, m_rt);

	// 画像の出力先を設定
	SetDrawScreen(m_rt);

	for (auto& effect : m_effects)
	{
		// rtにポストエフェクトを掛けたものをrtに再代入する
		effect->Draw(m_rt);
	}

	// 最後にrtを普通に描画
	SetDrawScreen(DX_SCREEN_BACK);

	// BACKを綺麗にしてからのほうがいいかな
	ClearDrawScreen();

	DrawGraph(0, 0, m_rt, false);

	// 多分この後にも何か描画しても正しく描画できるように作れたはず
}

void PostEffectManager::AddPostEffect(std::shared_ptr<PostEffect> effect)
{
	m_effects.push_back(effect);
}

void PostEffectManager::RemoveEffect(std::shared_ptr<PostEffect> removeEffect)
{
	// 登録されてなかったら
	if (std::find(m_effects.begin(), m_effects.end(), removeEffect) == m_effects.end())
	{
		// デバッグならエラー出す
		assert(false && "登録されてないポストエフェクトです");
		return;
	}

	auto it = std::remove(m_effects.begin(), m_effects.end(), removeEffect);
	m_effects.erase(it, m_effects.end());
}

void PostEffectManager::ClearEffect()
{
	m_effects.clear();
}