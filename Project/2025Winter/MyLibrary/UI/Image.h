#pragma once
#include "MyLibrary/Geometry/Vector2.h"
#include "MyLibrary/Geometry/Geometry.h"
#include "MyLibrary/Utility/RangeLimitedValue.h"

#include <string>
#include <array>

class Image
{
public:
	Image();

	void Init(const int& handle);
	void Init(const std::string& fileName);

	void Draw(const Vector2& pos) const;
	// 拡大値は適用されません 拡縮を使いたいときはRectRotaDrawを使ってね
	void RectDraw(const Vector2& pos, const Vector2& rectStart, const Vector2& rectEnd) const;
	// DrawRectRotaGraph　拡縮あり
	void RectRotaDraw(const Vector2& pos, const Vector2& rectStart, const Vector2& rectEnd, const float rad = 0.0f) const;

	void SetGraph(const std::string& fileName);

	// 現在の何倍の大きさにするか
	void ExpandGraph(const float& exRate);
	// 代入
	void SetScale(const float& value)    { m_expandRate = value; }
	// 現状から何度回転させるか
	void RotateGraph(const float& deg)    { m_angle += deg * Geometry::kDegToRad; }
	// 代入
	void SetAngle(const float& angleDeg)  { m_angle = angleDeg * Geometry::kDegToRad; }
	// SetDrawBlendModeをそのまま表に見せている
	void SetImageBlendMode(const int& blendmode, const float& pal)
	{
		m_blendMode = blendmode;
		m_blendPal = pal;
	}
	void SetImageBlendMode(const int& blendMode) { m_blendMode = blendMode; }
	void SetImageBlendParam (const float& pal)       { m_blendPal = pal; }
	void SetReverceFlagX  (const bool& value)	 { m_reverceX = value; }
	void SetReverceFlagY  (const bool& value)	 { m_reverceY = value; }
	void SetOffset		  (const Vector2& value) { m_offset = value; }
	int GetHandle() const { return m_handle; }
	
	const float& ExRate() const { return m_expandRate; }
	const float GetBlendParam() const { return m_blendPal.Value(); }
	// 画像のデータとしてのサイズを返します
	const Vector2 GetImageDataSize() const;
	// 今のスケールを考慮したピクセル幅を返します
	const Vector2 GetImageScaleSize() const;

	// 手動開放
	// MakeGraphなど、ImageStoreから取得していないハンドルはこれで開放する
	void DeleteImage();

private:
	int     m_handle;
	float   m_expandRate;
	float   m_angle;
	int     m_blendMode;
	RangeLimitedValue<float, 0.0f, 255.0f> m_blendPal;
	bool    m_reverceX;
	bool    m_reverceY;
	Vector2 m_offset;
};

