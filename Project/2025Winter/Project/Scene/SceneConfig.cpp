#include "SceneConfig.h"

#include "MyLibrary/Core/Input.h"
#include "MyLibrary/Scene/SceneController.h"
#include "MyLibrary/UI/UIController.h"
#include "MyLibrary/UI/Canvas.h"
#include "MyLibrary/UI/SelectableController.h"
#include "MyLibrary/Actor/ActorController.h"
#include "MyLibrary/Camera/Camera.h"
#include "MyLibrary/Time/TimeScale.h"
#include <DxLib.h>

#include "Project/Config/ConfigDataHolder.h"
#include "Project/Scene/SceneGame.h"
#include "Project//UI/ToggleImage.h"
#include "Project/UI/UIBar.h"
#include "Project/UI/UIImage.h"
#include "Project/UI/Dialog.h"

namespace
{
	constexpr float kChangeCameraSpeedValue = 0.1f;

	constexpr float kArrowMove = 10.0f;

	constexpr float kArrowMoveSpeed = 0.3f;
}

SceneConfig::SceneConfig()
{
	auto& config = ConfigDataHolder::GetInstance();
	m_eventList["CameraReverseH"] = [&]()
		{
			// カメラ水平反転テキスト
			config.InverseCameraReverseH();
			std::static_pointer_cast<ToggleImage>(m_UI->GetUI("CameraReverseHToggle"))->Toggle();
		};
	m_eventList["CameraReverseV"] = [&]()
		{
			config.InverseCameraReverseV();
			std::static_pointer_cast<ToggleImage>(m_UI->GetUI("CameraReverseVToggle"))->Toggle();
		};
	m_eventList["LeftCameraRotSpeed"] = [&]()
		{
			// 回転速度を変えてから、バーに反映
			config.SetCameraRotSpeed(config.GetCameraRotSpeed() - kChangeCameraSpeedValue);
			auto cameraRotBar = std::static_pointer_cast<UIBar>(m_UI->GetUI("CameraRotSpeedBar"));
			cameraRotBar->SetRatio(ConfigDataHolder::GetInstance().GetCameraRotSpeed());

			// 矢印を動かす
			m_isInputCameraRotLeft = true;

			printf("カメラスピード:%f\n", config.GetCameraRotSpeed());
		};
	m_eventList["RightCameraRotSpeed"] = [&]()
		{	
			config.SetCameraRotSpeed(config.GetCameraRotSpeed() + kChangeCameraSpeedValue);
			auto cameraRotBar = std::static_pointer_cast<UIBar>(m_UI->GetUI("CameraRotSpeedBar"));
			cameraRotBar->SetRatio(ConfigDataHolder::GetInstance().GetCameraRotSpeed());

			// 矢印を動かす
			m_isInputCameraRotRight = true;

			printf("カメラスピード:%f\n", config.GetCameraRotSpeed()); 
		};
	m_eventList["AutoLockOn"] = [&]()
		{
			config.InverseAutoLockOn();
			std::static_pointer_cast<ToggleImage>(m_UI->GetUI("AutoLockOnToggle"))->Toggle();
		};
	m_eventList["SaveConfig"] = [&]()
		{
			config.SaveData();
			printf("設定をセーブ\n");
		};
	m_eventList["TrashConfig"] = [&]()
		{
			// 変更を破棄
			TrashConfig();
		};
	m_eventList["InitConfig"] = [&]()
		{
			if (Dialog::Dialog("初期設定に戻します。\nよろしいですか？\n"))
			{
				// 初期化して
				config.ResetData();
				// ファイルに反映して
				config.SaveData();
				// UIにも反映する
				Reflect();
			}
		};
	m_eventList["ExitConfig"] = [&]()
		{
			// 設定に変更があるなら
			// 変更を破棄する警告を出す
			if (config.CheckChanges())
			{
				if (Dialog::Dialog("変更を破棄して戻ります。\nよろしいですか？\n"))
				{
					// 破棄して戻る
					TrashConfig();
				}
				else
				{
					// シーン遷移しない
					return;
				}
			}

			// 変更が何もないか、変更破棄を選択したときに遷移
			SceneController::GetInstance().RemoveSceneWithFade();
		};
}

void SceneConfig::Init()
{
	InitScene(ToString(SceneConfig));

	m_UI->GetCanvas("SceneConfig")->GetSelectableController()->SelectUI("CameraReverseH");

	Reflect();
	// イージングしない
	auto cameraRotBar = std::static_pointer_cast<UIBar>(m_UI->GetUI("CameraRotSpeedBar"));
	cameraRotBar->SetEaseSpeed(1.0f);

	// UI取得
	m_leftArrow = std::static_pointer_cast<UIImage>(m_UI->GetUI("CameraRotSpeedLeftArrow"));
	m_rightArrow = std::static_pointer_cast<UIImage>(m_UI->GetUI("CameraRotSpeedRightArrow"));

	// 初期位置取得
	m_tempLeftArrowPos = m_leftArrow.lock()->GetPos();
	m_tempRightArrowPos = m_rightArrow.lock()->GetPos();
}

void SceneConfig::Update()
{
	m_actors->Update();
	m_UI->Update();

	UpdateUIArrow();
}

void SceneConfig::Draw() const
{
	m_actors->Draw();

#if _DEBUG
	DrawString(0, 0, "Configシーン", 0xffffff);
#endif
}

void SceneConfig::Entry()
{
}

void SceneConfig::Leave()
{
}

void SceneConfig::TrashConfig()
{
	auto& config = ConfigDataHolder::GetInstance();

	config.LoadData();
	Reflect();
	printf("変更を破棄\n");
}

void SceneConfig::Reflect()
{
	auto& config = ConfigDataHolder::GetInstance();

	// 今の設定インスタンスの状態をUIに反映させる
	std::static_pointer_cast<UIBar>(m_UI->GetUI("CameraRotSpeedBar"))->
		SetRatio(config.GetCameraRotSpeed());
	auto cameraHToggle = std::static_pointer_cast<ToggleImage>(m_UI->GetUI("CameraReverseHToggle"));
	// 設定とUIに乖離があれば直す
	// 排他的論理和 https://dexall.co.jp/articles/?p=2195
	if (cameraHToggle->IsOn() ^ config.IsCameraReverseH())
	{
		cameraHToggle->Toggle();
	}
	auto cameraVToggle = std::static_pointer_cast<ToggleImage>(m_UI->GetUI("CameraReverseVToggle"));
	if (cameraVToggle->IsOn() ^ config.IsCameraReverseV())
	{
		cameraVToggle->Toggle();
	}
	auto autoLockOn = std::static_pointer_cast<ToggleImage>(m_UI->GetUI("AutoLockOnToggle"));
	if (autoLockOn->IsOn() ^ config.IsAutoLockOn())
	{
		autoLockOn->Toggle();
	}
}

void SceneConfig::UpdateUIArrow()
{
	// カメラ感度のバーを操作したときに左右の矢印にリアクションしてもらう
	// 三角関数で指定方向にちょっと動いて戻る

	if (m_isInputCameraRotLeft)
	{
		m_leftArrowMoveTimer += TimeScale::GetInstance().GetTimeScale() * kArrowMoveSpeed;

		m_leftArrow.lock()->SetPos(m_tempLeftArrowPos + Vector2{ -kArrowMove, 0.0f} * fabsf(sinf(m_leftArrowMoveTimer)));

		// 移動し終わったら
		if (m_leftArrowMoveTimer > Geometry::kPi)
		{
			// フラグたたむ
			m_isInputCameraRotLeft = false;
			m_leftArrowMoveTimer = 0.0f;
		}
	}

	if (m_isInputCameraRotRight)
	{
		m_rightArrowMoveTimer += TimeScale::GetInstance().GetTimeScale() * kArrowMoveSpeed;

		m_rightArrow.lock()->SetPos(m_tempRightArrowPos + Vector2{ kArrowMove, 0.0f } * fabsf(sinf(m_rightArrowMoveTimer)));

		// 移動し終わったら
		if (m_rightArrowMoveTimer > Geometry::kPi)
		{
			// フラグたたむ
			m_isInputCameraRotRight = false;
			m_rightArrowMoveTimer = 0.0f;
		}
	}
}
