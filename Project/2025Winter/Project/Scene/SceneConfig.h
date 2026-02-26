#pragma once
#include "MyLibrary/Scene/Scene.h"
#include "MyLibrary/Geometry/Vector2.h"

class UIController;
class UIImage;

class SceneConfig : public Scene
{
public:
	SceneConfig();

	void Init() override;
	void Update() override;
	void Draw() const override;

	void Entry() override;
	void Leave() override;

private:

	// カメラ感度を変えたときに左右の矢印を動かしたい
	bool m_isInputCameraRotRight = false;
	bool m_isInputCameraRotLeft = false;

	std::weak_ptr<UIImage> m_rightArrow;
	std::weak_ptr<UIImage> m_leftArrow;

	// 位置を変える際に基準を決める
	Vector2 m_tempRightArrowPos = Vector2::Zero();
	Vector2 m_tempLeftArrowPos = Vector2::Zero();

	float m_rightArrowMoveTimer = 0.0f;
	float m_leftArrowMoveTimer = 0.0f;

private:

	void TrashConfig();
	// UIに設定を反映する
	void Reflect();

	// カメラ感度の矢印用の処理
	void UpdateUIArrow();
};

