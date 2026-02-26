#include "Tutorial.h"

#include "MyLibrary/UI/UIController.h"
#include "MyLibrary/UI/Button.h"
#include "MyLibrary/Time/TimeScale.h"
#include "MyLibrary/UI/Canvas.h"

#include "Project/UI/UIImage.h"
#include "Project/UI/UIText.h"

namespace
{
	const std::string kMoveEventUI = "TutorialMove";
	const std::string kAttaclEventUI = "TutorialAttack";
	const std::string kSkillEventUI = "TutorialSkill";
	const std::string kCameraEventUI = "TutorialCamera";
	const std::string kSpecialEventUI = "TutorialSpecialAttack";
	const std::string kDodgeEventUI = "TutorialDodge";
	const std::string kLockOnEventUI = "TutorialLockOn";

	// 画像フェードの時間
	constexpr float kFadeTick = 30.0f;
}

Tutorial::Tutorial() 
{

}

void Tutorial::Init(std::weak_ptr<UIController> ui)
{
	m_UI = ui;

	// ハードコーディング
	m_tutorialEvents["Move"] = [&]()
		{
			// UI出す
			m_tutoCanvas = m_UI.lock()->LoadCanvas(kMoveEventUI);
			m_tutoUI = std::static_pointer_cast<UIImage>(m_tutoCanvas.lock()->GetUI("Move"));
		};
	m_tutorialEvents["Camera"] = [&]()
		{
			// UI出す
			m_tutoCanvas = m_UI.lock()->LoadCanvas(kCameraEventUI);
			m_tutoUI = std::static_pointer_cast<UIImage>(m_tutoCanvas.lock()->GetUI("Camera"));
		};
}

void Tutorial::Update()
{
	// 画像が切り替わったとき、前の画像と今の画像どちらもフェードする
	if (!m_isAppear) return;

	m_timer += TimeScale::GetInstance().GetTimeScale();

	// 0～255
	const float ratio = (m_timer / kFadeTick) * 255.0f;

	// もともとUIが表示されていないときは当然処理ができないので飛ばす
	if (!m_beforeUI.expired())
	{
		// 元のUIを透明にする
		m_beforeUI.lock()->GetImage()->SetImageBlendMode(DX_BLENDMODE_ALPHA, 255.0f - ratio);
	}

	// 前のUIが完全に消えたら表示
	if (ratio > 255.0f)
	{
		// ないときがある
		if (!m_tutoUI.expired())
		{
			m_tutoUI.lock()->GetImage()->SetImageBlendMode(DX_BLENDMODE_ALPHA, ratio - 255.0f);
		}
	}

	if (ratio > 255.0 * 2.0f)
	{
		// もともとのやつを削除
		// あれば
		if (!m_beforeCanvas.expired())
		{
			m_beforeCanvas.lock()->Delete();
			m_beforeCanvas.reset();
		}
		m_isAppear = false;
		m_timer = 0.0f;
	}
}

void Tutorial::ActivateEvent(const std::string& name)
{
	m_beforeCanvas = m_tutoCanvas;
	m_beforeUI = m_tutoUI;

	// イベント実行
	m_tutorialEvents[name]();

	m_tutoUI.lock()->GetImage()->SetImageBlendMode(DX_BLENDMODE_ALPHA, 0);
	m_isAppear = true;
}

void Tutorial::Delete()
{
	m_beforeCanvas = m_tutoCanvas;
	m_beforeUI = m_tutoUI;

	m_isAppear = true;

	// 画像消す
	m_tutoCanvas.lock()->Delete();
	m_tutoCanvas.reset();
	m_tutoUI.reset();
}