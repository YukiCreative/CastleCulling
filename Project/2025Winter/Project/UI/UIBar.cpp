#include "UIBar.h"
#include "MyLibrary/UI//Image.h"
#include "MyLibrary/Time/TimeScale.h"

#include "Project/CSV/UIStatus.h"

#include <algorithm>
#include <cmath>

UIBar::UIBar()
{
}

void UIBar::Init(std::shared_ptr<UIStatus> data)
{
	m_data = data;

	m_image = std::make_shared<Image>();
	m_image->Init(m_data->imgName);
	m_image->SetScale(m_data->scale);
}

void UIBar::Init(const std::string& uiName, const std::string& imgName)
{
	// UIImageと同じ感じ
	m_data = std::make_shared<UIStatus>();
	m_data->name = uiName;
	m_data->kind = "UIBar";
	m_data->imgName = imgName;

	m_image = std::make_shared<Image>();
	m_image->Init(m_data->imgName);
	m_image->SetScale(m_data->scale);
}

void UIBar::Update()
{
	// ratioのイージング
	m_easeTime += m_easeSpeed.Value() * TimeScale::GetInstance().GetTimeScale();
}

void UIBar::Draw() const
{
	Vector2 rectEnd = m_image->GetImageDataSize();
	float drawHpRatio = std::lerp(m_beforeRatio.Value(), m_targetRatio.Value(), Geometry::Easing(m_easeTime, m_easeKind));
	rectEnd.x *= drawHpRatio;
	// ゲージが減っていく毎に中心がずれるので補正してあげないといけない
	Vector2 centerOffset = m_image->GetImageScaleSize() * (1.0f - drawHpRatio);
	centerOffset.y = 0.0f;
	m_image->RectRotaDraw(m_data->pos - centerOffset * 0.5f, Vector2::Zero(), rectEnd);
}

void UIBar::SetRatio(const RangeLimitedValue<float, 0.0f, 1.0f> ratio)
{
	// 今までのゴールを開始値に
	m_beforeRatio = m_targetRatio;
	m_targetRatio = ratio;
	// イージングやりなおし
	m_easeTime.SetMin();
}

void UIBar::SetRatioNoEase(const RangeLimitedValue<float, 0.0f, 1.0f> ratio)
{
	m_beforeRatio = ratio;
	m_targetRatio = ratio;
	m_easeTime = 1.0f;
}

void UIBar::SetEaseSpeed(const RangeLimitedValue<float, 0.0f, 1.0f> speed)
{
	m_easeSpeed = speed;
}

void UIBar::SetEaseKind(const Geometry::EasingKind& kind)
{
	m_easeKind = kind;
}

void UIBar::Commit()
{
	// m_dataに新しいスケール値が入っているかもしれないのでスケールを反映
	m_image->SetScale(m_data->scale);
}
