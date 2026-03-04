#include "PlayerUI.h"

#include "MyLibrary/Geometry/Geometry.h"
#include "MyLibrary/UI/UIController.h"

#include "Project/Player/Player.h"
#include "Project/UI/UIBar.h"
#include "Project/UI/UIImage.h"

#include <DxLib.h>

namespace
{
	// ダメージ演出の赤ゲージが消えるまでの時間
	constexpr int kHPDamageDelay = 60;
	constexpr int kSPDamageDelay = 60;

	constexpr float kHealBlinkSpeed = 0.1f;
	// Alphaがこの値まで来たら透明になったとする
	constexpr int kEndBlinkThreshold = 5;
}

void PlayerUI::Init(std::shared_ptr<Player> player, std::weak_ptr<UIController> uiController)
{
	m_player = player;
	m_hpBar = std::static_pointer_cast<UIBar>(uiController.lock()->GetUI("HPFill"));
	m_hpBarDamage = std::static_pointer_cast<UIBar>(uiController.lock()->GetUI("HPDamage"));
	m_hpBarHeal = std::static_pointer_cast<UIBar>(uiController.lock()->GetUI("HPHeal"));
	m_spBar = std::static_pointer_cast<UIBar>(uiController.lock()->GetUI("SPFill"));
	m_spBarDamage = std::static_pointer_cast<UIBar>(uiController.lock()->GetUI("SPDamage"));
	m_lockOnCursor = std::static_pointer_cast<UIImage>(uiController.lock()->GetUI("LockOnCursor"));
	m_specialAttackGuide = std::static_pointer_cast<UIImage>(uiController.lock()->GetUI("SPMaxGuide"));
	m_specialHighlight = std::static_pointer_cast<UIBar>(uiController.lock()->GetUI("SPMax"));

	m_hpBar->SetEaseKind(Geometry::EasingKind::kOutQuart);
	m_hpBarDamage->SetEaseKind(Geometry::EasingKind::kOutQuart);
	m_hpBarHeal->SetEaseKind(Geometry::EasingKind::kOutQuart);
	m_spBar->SetEaseKind(Geometry::EasingKind::kOutQuart);
	m_spBarDamage->SetEaseKind(Geometry::EasingKind::kOutQuart);
	m_specialHighlight->SetEaseKind(Geometry::EasingKind::kOutQuart);
	// SPは最初0
	m_spBar->SetRatioNoEase(0.0f);
	m_spBarDamage->SetRatioNoEase(0.0f);
	m_specialHighlight->SetRatioNoEase(0.0f);
	// 必殺技のガイドを非表示に
	m_specialAttackGuide->GetImage()->SetImageBlendMode(DX_BLENDMODE_ALPHA, 0.0f);

	// 回復用バーの透明度の処理をONにする
	m_hpBarHeal->GetImage()->SetImageBlendMode(DX_BLENDMODE_ALPHA, 0);
	m_specialHighlight->GetImage()->SetImageBlendMode(DX_BLENDMODE_ALPHA, 0);
}

void PlayerUI::UpdateUIParam()
{
	// HPに変化があったら
	const float hpBarRatio = m_hpBar->GetRatio();
	const float nowHPRatio = m_player->GetHPRatio();
	if (fabsf(hpBarRatio - nowHPRatio) > Geometry::kEpsilon)
	{
		m_hpBar->SetRatio(nowHPRatio);

		// HPに変化がありました
		m_changeHPRatioTimer = 0;

		// もしHPが増えていたら回復演出を出したい
		if (nowHPRatio - hpBarRatio > 0.0f)
		{
			m_isHealing = true;
		}
	}

	// もし回復中なら
	if (m_isHealing)
	{
		// TimeScaleを加算して三角関数で白いバーの透明度を変える
		m_alphaTimer += TimeScale::GetInstance().GetTimeScale() * kHealBlinkSpeed;
		const int alpha = static_cast<int>(std::sin(m_alphaTimer) * 255.0f);
		m_hpBarHeal->GetImage()->SetImageBlendParam(static_cast<float>(alpha));

		bool endEase = !m_hpBar->IsEasing();
		// 回復が終わり、かつ色が元の色に戻ったタイミングで
		if (endEase && alpha < kEndBlinkThreshold)
		{
			// 後片付け
			m_isHealing = false;
			m_alphaTimer = 0.0f;
			// 完全に透明に
			m_hpBarHeal->GetImage()->SetImageBlendParam(0);
		}
	}

	// もしHPに変化があって一定時間経過したら
	if (m_changeHPRatioTimer == kHPDamageDelay) // "ちょうど"が判定できるのがintのいい所
	{
		// ダメージバーをイージング
		m_hpBarDamage->SetRatio(nowHPRatio);
	}

	// SPに変化があったら
	const float spBarRatio = m_spBar->GetRatio();
	const float nowSPRatio = m_player->GetSPRatio();
	if (fabsf(spBarRatio - nowSPRatio) > Geometry::kEpsilon)
	{
		m_spBar->SetRatio(nowSPRatio);
		m_spBarDamage->SetRatio(nowSPRatio);
		m_specialHighlight->SetRatio(nowSPRatio);
	}

	// もしSPに変化があって一定時間経過したら
	if (m_changeSPRatioTimer == kSPDamageDelay) // "ちょうど"が判定できるのがintのいい所
	{
		// ダメージバーをイージング
		m_spBarDamage->SetRatio(nowSPRatio);
	}

	// SPが100%なら
	// SPガイドを表示
	if (m_spBar->GetRatio() > 1.0f - Geometry::kEpsilon)
	{
		m_specialGuideTimer += TimeScale::GetInstance().GetTimeScale();
		m_specialAttackGuide->GetImage()->SetImageBlendParam(255);
		//SPを光らせる
		// TimeScaleを加算して三角関数で白いバーの透明度を変える
		m_alphaTimer += TimeScale::GetInstance().GetTimeScale() * kHealBlinkSpeed;
		const int alpha = static_cast<int>(std::sin(m_alphaTimer) * 255.0f);
		m_specialHighlight->GetImage()->SetImageBlendParam(static_cast<float>(alpha));
	}
	else
	{
		// ガイドと、強調表示を消す
		m_specialAttackGuide->GetImage()->SetImageBlendParam(0);
		m_specialHighlight->GetImage()->SetImageBlendParam(0);
	}
	m_specialAttackGuide->Commit();

	// ロックオンしている時、その敵の上にカーソルを移動させる
	if (m_player->IsLockOn())
	{
		auto lockOnActor = m_player->GetLockOnActor().lock();
		Vector3 screenPos = ConvWorldPosToScreenPos(lockOnActor->GetPos() + lockOnActor->GetLockOnOffset());
		m_lockOnCursor->SetPos({ screenPos.x, screenPos.y});

		m_lockOnCursor->SetIsDraw(true);
	}
	else
	{
		m_lockOnCursor->SetIsDraw(false);
	}

	// 最後に各タイマーを進める
	++m_changeHPRatioTimer;
	++m_changeSPRatioTimer;
}
