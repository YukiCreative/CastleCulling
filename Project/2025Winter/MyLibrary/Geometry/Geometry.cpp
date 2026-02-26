#include "Geometry.h"
#include <cmath>
#include <algorithm>
#include <cassert>

Vector3 Geometry::GetRotatedPosUpVecY(const Vector3& movePos, const Vector3& basePos, const float rad)
{
	// basePosが原点だった時のmovePosの位置を出す
	const Vector3 movedPos = movePos - basePos;
	// 出した位置を、原点を中心に回転させる
	const Vector3 rotatedMovedPos = VTransform(movedPos, MGetRotY(rad));
	// targetPosを原点に戻す
	const Vector3 movedRotatedMovedPos = rotatedMovedPos + basePos;
	// これを返す
	return movedRotatedMovedPos;
}

MATRIX Geometry::GetRotateMatrixUpVecY(const Vector3& movePos, const Vector3& basePos, const float rad)
{
	// ずらす
	const MATRIX moveMat = MGetTranslate(-basePos);
	// 回す
	const MATRIX rotateMat = MGetRotY(rad);
	const MATRIX rotatedMovedMat = MMult(moveMat, rotateMat);
	// 逆に戻していく
	const MATRIX returnMat = MGetTranslate(basePos);
	const MATRIX movedRotatedMovedMat = MMult(rotatedMovedMat, returnMat);

	return movedRotatedMovedMat;
}

Vector3 Geometry::GetRotatedPosAnyUpVec(const Vector3& movePos, const Vector3& basePos, const Vector3& axis, const float rad)
{
	// basePosが原点だった時のmovePosの位置を出す
	const Vector3 movedPos = movePos - basePos;
	// 出した位置を、原点を中心に回転させる
	const Vector3 rotatedMovedPos = VTransform(movedPos, MGetRotY(rad));
	// targetPosを原点に戻す
	const Vector3 movedRotatedMovedPos = rotatedMovedPos + basePos;
	// これを返す
	return movedRotatedMovedPos;
}

float Geometry::Corner(const Vector3& a, const Vector3& b)
{
	const float aMag = a.Magnitude();
	const float bMag = b.Magnitude();

	if (aMag < 0.001f || bMag < 0.001f)
	{
		return 0;
	}

	// floatの誤差を収める
	auto cosign = a.Dot(b) / (aMag * bMag);
	cosign = std::clamp(cosign, -1.0f, 1.0f);

	float rad = acosf(cosign);

	if (!isfinite(rad))
	{
		assert(false && "止まった");
	}

	return rad;
}

Vector3 Geometry::PointSegmentNearestPos(const Vector3& point, const Vector3& lineStart, const Vector3& lineEnd)
{
	const Vector3 diff = point - lineStart;

	const Vector3 lineDir    = lineEnd - lineStart;
	const Vector3 lineDirN   = lineDir.GetNormalize();
	const float   lineLength = lineDir.Magnitude();

	float projection = diff.Dot(lineDirN);

	projection = std::clamp(projection, 0.0f, lineLength);

	return lineStart + lineDirN * projection;
}

std::array<Vector3, 2> Geometry::CalcLineMinPos(const Vector3& startA, const Vector3& endA, const Vector3& startB, const Vector3& endB)
{
	float t, s;
	Vector3 minPos1, minPos2;

	const Vector3 posA = (startA + endA) * 0.5f;
	const Vector3 posB = (startB + endB) * 0.5f;

	// 正規化されていない線分が必要
	const Vector3 dirA = endA - posA;
	const Vector3 dirB = endB - posB;

	const Vector3 deltaPos = posB - posA;
	const Vector3 dirNormal = dirA.Cross(dirB);

	// カプセルが平行かどうか
	if (dirNormal.SqrMagnitude() < 0.01f)
	{
		// 平行

		// Aの適当な端点から、一番近いBの点を求める
		// そこから、一番近いAの点を求める
		// 出た二つの点が最近接点

		minPos2 = Geometry::PointSegmentNearestPos(startA, startB, endB);

		minPos1 = Geometry::PointSegmentNearestPos(minPos2, startA, endA);
	}
	else
	{
		// 平行でない

		// 行列で連立方程式が解けるらしい
		MATRIX matSolve = MGetAxis1
		(
			dirA,
			-dirB,
			dirNormal,
			{ 0,0,0 }
		);

		matSolve = MInverse(matSolve);

		s = Vector3{ matSolve.m[0][0],matSolve.m[1][0] ,matSolve.m[2][0] }.Dot(deltaPos);
		t = Vector3{ matSolve.m[0][1],matSolve.m[1][1] ,matSolve.m[2][1] }.Dot(deltaPos);

		// clamp
		s = std::clamp(s, -1.0f, 1.0f);
		t = std::clamp(t, -1.0f, 1.0f);

		minPos1 = posA + dirA * s;
		minPos2 = posB + dirB * t;

		// 最近接点が端になった時の挙動がおかしかったので修正
		if (s <= -0.9999f || s >= 0.9999f)
		{
			// 計算しなおす
			minPos2 = Geometry::PointSegmentNearestPos(minPos1, startB, endB);
		}
		if (t <= -0.9999f || t >= 0.9999f)
		{
			minPos1 = Geometry::PointSegmentNearestPos(minPos2, startA, endA);
		}
	}

	return { minPos1, minPos2 };
}

MATRIX Geometry::GetMatXYZ(const float x, const float y, const float z)
{
	auto xRot = MGetRotX(x);
	auto yRot = MGetRotX(y);
	auto zRot = MGetRotX(z);

	return MMult(MMult(xRot,yRot),zRot);
}

float Geometry::Easing(RangeLimitedValue<float, 0.0f, 1.0f> time, EasingKind kind)
{
	switch (kind)
	{
	case Geometry::EasingKind::kLinear:
		// そのまま返す
		return time.Value();
	case Geometry::EasingKind::kOutQuart:
		// https://easings.net/ja#easeOutQuart
		return 1 - static_cast<float>(pow(1 - time.Value(), 4));
	case Geometry::EasingKind::kInOutQuint:
		// https://easings.net/ja#easeInOutQuint
		return (time.Value() < 0.5f) ? 16 * static_cast<float>(pow(time.Value(), 5)) : 1 - static_cast<float>(pow(-2 * time.Value() + 2, 5)) / 2;
	case Geometry::EasingKind::kInExpo:
		// https://easings.net/ja#easeInExpo
		return static_cast<float>(time.IsMin() ? 0.0f : std::pow(2, 10 * time.Value() - 10));
	case Geometry::EasingKind::kOutExpo:
		// https://easings.net/ja#easeOutExpo
		return static_cast<float>(time.IsMax() ? 1.0f : 1.0f - std::pow(2, -10.0f * time.Value()));
	case Geometry::EasingKind::kOutElastic:
		// https://easings.net/ja#easeOutElastic
		if (time.IsMin()) return 0.0f;
		if (time.IsMax()) return 1.0f;
		return static_cast<float>(std::pow(2, -10 * time.Value()) * std::sinf((time.Value() * 10 - 0.75f) * ((2 * kPi) / 3)) + 1);
	case Geometry::EasingKind::kOutQuad:
		// https://easings.net/ja#easeOutQuad
		return 1 - (1 - time.Value()) * (1 - time.Value());
	default:
		assert(false && "列挙に処理が作られていない");
		return time.Value(); // 警告消し
	}
}
