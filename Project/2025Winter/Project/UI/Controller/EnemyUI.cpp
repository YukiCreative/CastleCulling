#include "EnemyUI.h"

#include "MyLibrary/UI/UIController.h"
#include "MyLibrary/UI/Canvas.h"

#include "Project/Enemy/Enemy.h"
#include "Project/UI/UIImage.h"
#include "Project/UI/UIBar.h"

#include <DxLib.h>

namespace
{
	// ダメージ演出の赤ゲージが消えるまでの時間
	constexpr int kHPDamageDelay = 60;

	// 画像
	const std::string kBaseName = "EnemyHPBase.png";
	const std::string kFillName = "EnemyHPFill.png";
	const std::string kDamageName = "EnemyHPDamage.png";
	const std::string kImgBaseName = "EnemyHP_Base.png";
	const std::string kImgFillName = "EnemyHP_Fill.png";
	const std::string kImgDamageName = "EnemyHP_Damage.png";

	constexpr float kBarScale = 0.1f;

	// UIを非表示にするのがめんどくさかったので遠くに追いやった
	const Vector2 kFarAwayPos = {9999.0f, 9999.0f};

	const std::string kCanvasName = "EnemyUI";
}

void EnemyUI::Init(std::weak_ptr<Enemy> parent, std::shared_ptr<UIController> ui)
{
	m_parent = parent;

	// このクラスが生成されたとき、UIControllerにUIを追加する
	// 敵のHPは複数インスタンス化されるので、このクラス内で作らないと取得できない
	m_hpBase = std::make_shared<UIImage>();
	m_hpBase->Init(kBaseName, kImgBaseName);
	m_hpFill = std::make_shared<UIBar>();
	m_hpFill->Init(kFillName, kImgFillName);
	m_hpDamage = std::make_shared<UIBar>();
	m_hpDamage->Init(kDamageName, kImgDamageName);

	// Canvas生成
	auto canvas = ui->CreateCanvas(kCanvasName);

	canvas->AddUI(m_hpBase);
	canvas->AddUI(m_hpDamage);
	canvas->AddUI(m_hpFill);

	// そざいが　でかかった
	m_hpBase->SetScale(kBarScale);
	m_hpFill->SetScale(kBarScale);
	m_hpDamage->SetScale(kBarScale);

	m_hpBase->Commit();
	m_hpFill->Commit();
	m_hpDamage->Commit();
}

void EnemyUI::Update()
{
	auto parent = m_parent.lock();

	// 自分の親の頭上に位置する
	const auto temp = ConvWorldPosToScreenPos(parent->GetHPUIPos());
	const Vector2 screenPos = { temp.x, temp.y };
	// カメラ外に敵がいる場合は表示しない
	if (temp.z < 0.0f || temp.z > 1.0f)
	{
		m_hpBase->SetPos(kFarAwayPos);
		m_hpFill->SetPos(kFarAwayPos);
		m_hpDamage->SetPos(kFarAwayPos);
	}
	else
	{
		m_hpBase->SetPos(screenPos);
		m_hpFill->SetPos(screenPos);
		m_hpDamage->SetPos(screenPos);
	}
	
	// HPに変化があったら
	// 以降Playerと同じ
	const float hpBarRatio = m_hpFill->GetRatio();
	const float nowHPRatio = parent->GetHPRatio();
	if (fabsf(hpBarRatio - nowHPRatio) > Geometry::kEpsilon)
	{
		m_hpFill->SetRatio(nowHPRatio);

		// HPに変化がありました
		m_changeHPRatioTimer = 0;
	}

	// もしHPに変化があって一定時間経過したら
	if (m_changeHPRatioTimer == kHPDamageDelay) // "ちょうど"が判定できるのがintのいい所
	{
		// ダメージバーをイージング
		m_hpDamage->SetRatio(nowHPRatio);
	}

	// HPタイマー
	++m_changeHPRatioTimer;
}

void EnemyUI::Destroy()
{
	m_hpBase->Delete();
	m_hpFill->Delete();
	m_hpDamage->Delete();
}
