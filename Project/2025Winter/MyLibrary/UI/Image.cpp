#include "Image.h"
#include "../Geometry/Vector2.h"
#include <cassert>
#include <DxLib.h>
#include <string>
#include "ImageStore.h"

Image::Image() :
	m_expandRate(1.0f),
	m_angle     (0.0f),
	m_blendMode (DX_BLENDMODE_NOBLEND),
	m_blendPal  (0),
	m_reverceX  (false),
	m_reverceY  (false),
	m_offset    (),
	m_handle(-1)
{
}

void Image::Init(const int& handle)
{
	m_handle = handle;
}

void Image::Init(const std::string& fileName)
{
	SetGraph(fileName);
}

void Image::Draw(const Vector2& pos) const
{
	Vector2 correctedPos = pos + m_offset;
	SetDrawBlendMode(m_blendMode, static_cast<int>(m_blendPal.Value()));
	DrawRotaGraph(static_cast<int>(correctedPos.x), static_cast<int>(correctedPos.y), static_cast<double>(m_expandRate),
		static_cast<double>(m_angle), m_handle, true, m_reverceX, m_reverceY);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

void Image::RectDraw(const Vector2& pos, const Vector2& rectStart, const Vector2& rectEnd) const
{
	Vector2 correctedPos = pos + m_offset;
	SetDrawBlendMode(m_blendMode, static_cast<int>(m_blendPal.Value()));
	DrawRectGraph(static_cast<int>(correctedPos.x), static_cast<int>(correctedPos.y), static_cast<int>(rectStart.x), static_cast<int>(rectStart.y),
		static_cast<int>(rectEnd.x), static_cast<int>(rectEnd.y),
		m_handle, true, m_reverceX, m_reverceY);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

void Image::RectRotaDraw(const Vector2& pos, const Vector2& rectStart, const Vector2& rectEnd, const float rad) const
{
	Vector2 correctedPos = pos + m_offset;
	SetDrawBlendMode(m_blendMode, static_cast<int>(m_blendPal.Value()));
	DrawRectRotaGraph(static_cast<int>(correctedPos.x), static_cast<int>(correctedPos.y), static_cast<int>(rectStart.x), static_cast<int>(rectStart.y),
		static_cast<int>(rectEnd.x), static_cast<int>(rectEnd.y),
		m_expandRate, rad,
		m_handle, true, m_reverceX, m_reverceY);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

void Image::SetGraph(const std::string& fileName)
{
	// ハンドルを貰う
	m_handle = ImageStore::GetInstance().GetGraph(fileName);
}

void Image::ExpandGraph(const float& exRate)
{
	m_expandRate *= exRate;
}

const Vector2 Image::GetImageDataSize() const
{
	int sX, sY;
	GetGraphSize(m_handle, &sX, &sY);
	return { static_cast<float>(sX), static_cast<float>(sY) };
}

const Vector2 Image::GetImageScaleSize() const
{
	// もともとのサイズにスケールを掛ける
	return GetImageDataSize() * m_expandRate;
}

void Image::DeleteImage()
{
	DeleteGraph(m_handle);
}
