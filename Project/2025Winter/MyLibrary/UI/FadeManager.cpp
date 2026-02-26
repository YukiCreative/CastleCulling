#include "FadeManager.h"

#include "MyLibrary/Utility/Game.h"
#include "MyLibrary/UI/Image.h"

#include <DxLib.h>

namespace
{
	// フェードのパラメータの最大値
	constexpr float kFadeParamMax = 255.0f;
	// 最大値 / フレーム数
	constexpr float kInitFadeSpeed = kFadeParamMax / 40.0f;
}

FadeManager::FadeManager() :
	m_fadeImage(),
	m_fadeParam(),
	m_fadeSpeed(kInitFadeSpeed)
{
}

FadeManager::~FadeManager()
{
	// 自分で作成した画像なので自分で消さないといけない
	m_fadeImage->DeleteImage();
}

FadeManager& FadeManager::GetInstance()
{
	static FadeManager instance;
	return instance;
}

void FadeManager::Init()
{
	// 今の画像のサイズで真っ黒な画像を作る
	auto fadeImage = MakeGraph(Game::kScreenWidth, Game::kScreenHeight);
	FillGraph(fadeImage, 0, 0, 0);

	m_fadeImage = std::make_shared<Image>();
	m_fadeImage->Init(fadeImage);
	m_fadeParam.SetMax();
	m_fadeImage->SetImageBlendMode(DX_BLENDMODE_ALPHA, m_fadeParam.Value());
}

void FadeManager::Update()
{
	(this->*m_fadeState)();
}

void FadeManager::Draw() const
{
	// 画面全体にピッタリ合うように画像を描画
	m_fadeImage->Draw({ Game::kScreenHalfWidth, Game::kScreenHalfHeight });
}

void FadeManager::FadeOutIn(const int frame)
{
	// フェードアウト開始
	m_fadeState = &FadeManager::FadeOutUpdate;

	// フェードアウトが終わったらすぐにフェードインしたい
	m_isFadeOutIn = true;

	// フェードにかける時間を設定
	m_fadeSpeed = kFadeParamMax / frame;
}

void FadeManager::FadeOutIn(const int frame, std::function<void()> onFadeOut)
{
	// フェードアウト開始
	m_fadeState = &FadeManager::FadeOutUpdate;

	// フェードアウトが終わったらすぐにフェードインしたい
	m_isFadeOutIn = true;

	// フェードにかける時間を設定
	m_fadeSpeed = kFadeParamMax / frame;

	// 完了時関数を設定
	m_onCompleteFunction = onFadeOut;
}

void FadeManager::FadeIn(const int frame)
{
	// フェードイン開始
	m_fadeState = &FadeManager::FadeInUpdate;

	// フェードにかける時間を設定
	m_fadeSpeed = kFadeParamMax / frame;
}

void FadeManager::FadeIn(const int frame, std::function<void()> onComplete)
{
	// フェードイン開始
	m_fadeState = &FadeManager::FadeInUpdate;

	// フェードにかける時間を設定
	m_fadeSpeed = kFadeParamMax / frame;

	// 完了時関数を設定
	m_onCompleteFunction = onComplete;
}

void FadeManager::FadeOut(const int frame)
{
	// フェードアウト開始
	m_fadeState = &FadeManager::FadeOutUpdate;

	// フェードにかける時間を設定
	m_fadeSpeed = kFadeParamMax / frame;
}

void FadeManager::FadeOut(const int frame, std::function<void()> onComplete)
{
	// フェードアウト開始
	m_fadeState = &FadeManager::FadeOutUpdate;

	// フェードにかける時間を設定
	m_fadeSpeed = kFadeParamMax / frame;

	// 完了時関数を設定
	m_onCompleteFunction = onComplete;
}

void FadeManager::FadeInUpdate()
{
	// 透明度を下げる
	m_fadeParam -= m_fadeSpeed;

	// 完全に透明になったらNormalUpdateへ
	if (IsEndFadeIn())
	{
		m_fadeState = &FadeManager::NormalUpdate;

		// この際に完了時関数が存在したらそれを実行
		if (m_onCompleteFunction)
		{
			m_onCompleteFunction();
			// 完了時関数を空にする
			m_onCompleteFunction = nullptr;
			return;
		}
	}

	m_fadeImage->SetImageBlendParam(m_fadeParam.Value());
}

void FadeManager::FadeOutUpdate()
{
	// 透明度を上げる
	m_fadeParam += m_fadeSpeed;

	// 完全に不透明になったら
	if (IsEndFadeOut())
	{
		// すぐにフェードインしてほしいのかそうでないのかで分かれる
		if (m_isFadeOutIn)
		{
			m_fadeState = &FadeManager::FadeInUpdate;
			// フラグを回収する
			m_isFadeOutIn = false;
		}
		else
		{
			m_fadeState = &FadeManager::NormalUpdate;
		}

		// この際に完了時関数が存在したらそれを実行
		if (m_onCompleteFunction)
		{
			m_onCompleteFunction();
			// 完了時関数を空にする
			m_onCompleteFunction = nullptr;
			return;
		}
	}

	m_fadeImage->SetImageBlendParam(m_fadeParam.Value());
}

void FadeManager::NormalUpdate()
{
	// 何もしない　平和だ
}

bool FadeManager::IsEndFadeOut() const
{
	return m_fadeParam.IsMax();
}

bool FadeManager::IsEndFadeIn() const
{
	return m_fadeParam.IsMin();
}