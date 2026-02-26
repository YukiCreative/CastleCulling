#pragma once
#include "MyLibrary/UI/Image.h"
#include "MyLibrary/Utility/RangeLimitedValue.h"

#include <memory>
#include <functional>

// フェードインアウトをつかさどります
class FadeManager
{
private:
	FadeManager();
	FadeManager(const FadeManager&) = delete;
	void operator=(const FadeManager&) = delete;

public:

	~FadeManager();

	static FadeManager& GetInstance();

	void Init();

	void Update();

	void Draw() const;

	// 画面を暗くして、また明るくする
	void FadeOutIn(const int frame);
	// フェードアウトした後に実行する処理を設定できる
	// シーン遷移などに使える
	void FadeOutIn(const int frame, std::function<void()> onFadeOut);

	// フェードイン開始
	// frame:完全にフェードする時間
	void FadeIn(const int frame);
	// フェードイン、完了時に処理を実行するver
	void FadeIn(const int frame, std::function<void()> onComplete);
	// フェードアウト開始
	// frame:フェード時間
	void FadeOut(const int frame);
	// フェードアウト、完了時に処理を実行するver
	void FadeOut(const int frame, std::function<void()> onComplete);

private:

	float m_fadeSpeed;

	std::shared_ptr<Image> m_fadeImage;

	using FadeParam = RangeLimitedValue<float, 0.0f, 255.0f>;
	FadeParam m_fadeParam;

	// フェードインアウトをメンバ関数ポインタで状態管理する
	using FadeState_t = void(FadeManager::*)();
	FadeState_t m_fadeState = &FadeManager::NormalUpdate;

	std::function<void()> m_onCompleteFunction;

	// これがフェードアウトインなのかどうか
	bool m_isFadeOutIn = false;

private:

	void FadeInUpdate();
	void FadeOutUpdate();
	// フェードインもフェードアウトもしない状態
	void NormalUpdate();

	bool IsEndFadeOut() const;
	bool IsEndFadeIn() const;
};