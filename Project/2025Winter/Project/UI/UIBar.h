#pragma once

#include "MyLibrary/UI/UIBase.h"
#include "MyLibrary/Utility/RangeLimitedValue.h"
#include "MyLibrary/Geometry/Geometry.h"

class Image;

// UIのバー　伸びたり縮んだりするやつ
// HPとか
class UIBar : public UIBase
{
public:
	UIBar();

	void Init(std::shared_ptr<UIStatus> data);
	// 手動生成
	void Init(const std::string& uiName, const std::string& imgName);
	void Update() override;
	void Draw() const override;

	// 割合でバーの伸び具合を設定
	void SetRatio(const RangeLimitedValue<float, 0.0f, 1.0f> ratio);
	// イージングなし
	void SetRatioNoEase(const RangeLimitedValue<float, 0.0f, 1.0f> ratio);
	// 0～1
	float GetRatio() const { return m_targetRatio.Value(); }
	// イージングしているか
	bool IsEasing() const { return !m_easeTime.IsMax(); }
	void SetEaseSpeed(const  RangeLimitedValue<float, 0.0f, 1.0f> speed);
	void SetEaseKind(const Geometry::EasingKind& kind);

	// バーの画像を直接いじりたいときにどうぞ
	std::shared_ptr<Image> GetImage() const { return m_image; }

	void Commit() override;

private:

	// バー
	std::shared_ptr<Image> m_image;

	// 攻撃を受ける前の値
	RangeLimitedValue<float, 0.0f, 1.0f> m_beforeRatio = 1.0f;
	// 実際の値
	RangeLimitedValue<float, 0.0f, 1.0f> m_targetRatio = 1.0f;
	// 受ける前→実際の値の進行度
	RangeLimitedValue<float, 0.0f, 1.0f> m_easeTime = 0.0f;
	// イージングの速度
	// 1.0だとイージングしない
	RangeLimitedValue<float, 0.0f, 1.0f> m_easeSpeed = 0.05f;
	// イージングの種類
	Geometry::EasingKind m_easeKind = Geometry::EasingKind::kLinear;
};

