#pragma once

#include "Vector2.h"
#include "Vector3.h"
#include "../Utility/RangeLimitedValue.h"

#include <DxLib.h>
#include <array>

namespace Geometry
{
	constexpr float kPi = 3.14159265f;
	constexpr float kRadToDeg = 180 / kPi;
	constexpr float kDegToRad = kPi / 180;
	// floatの誤差を考慮したいときに
	constexpr float kEpsilon = 0.0001f;

	// movePosがbasePosを回転の中心にY軸方向にrad回転した位置を返す
	Vector3 GetRotatedPosUpVecY(const Vector3& movePos, const Vector3& basePos, const float rad);

	// GetRotatedPosUpVecYの関数の行列を返すVer
	MATRIX GetRotateMatrixUpVecY(const Vector3& movePos, const Vector3& basePos, const float rad);

	// GetRotatedPosUpVecYの任意回転軸Ver
	Vector3 GetRotatedPosAnyUpVec(const Vector3& movePos, const Vector3& basePos, const Vector3& axis, const float rad);

	// 二つの3次元ベクトルのなす角(ラジアン)
	// 正負は分かりません
	float Corner(const Vector3& a, const Vector3& b);

	// 点と線分との、線分上で一番近い点を出します
	Vector3 PointSegmentNearestPos(const Vector3& point, const Vector3& lineStart, const Vector3& lineEnd);

	// 二つの線分の最近接点二つを返します
	std::array<Vector3, 2> CalcLineMinPos(const Vector3& startA, const Vector3& endA, const Vector3& startB, const Vector3& endB);

	// XYZ回転(ラジアン)
	MATRIX GetMatXYZ(const float x, const float y, const float z);

	enum class EasingKind
	{
		kLinear,
		kOutQuart,
		kInOutQuint,
		kInExpo,
		kOutExpo,
		kOutElastic,
		kOutQuad,
	};

	// 0～1の値を指定されたイージング関数で計算した値に変換して返します
	float Easing(RangeLimitedValue<float, 0.0f, 1.0f> time, EasingKind kind);
}