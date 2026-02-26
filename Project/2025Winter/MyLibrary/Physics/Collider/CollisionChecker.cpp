#include "../../Actor/Actor.h"
#include "CapsuleCollider.h"
#include "../Collidable.h"
#include "CollisionChecker.h"
#include "../../Geometry/Geometry.h"
#include "SphereCollider.h"
#include "MeshCollider.h"
#include "../Rigid.h"
#include <algorithm>
#include <array>
#include <DxLib.h>

namespace
{
	// この値まで床判定
	// 一番左の数値が床と判定するまでの角度
	// 数字が増えるほど急な坂
	constexpr float kFloorThreshold = 60.0f * Geometry::kDegToRad;

	// ポリゴンの当たり判定の端の押し戻し補正
	constexpr float kPolygonEdgeOverlapMult = 0.1f;
	// ポリゴンの押し戻し(瞬間移動)に対する速度消滅補正
	constexpr float kPolygonPushBackVelMult = 0.5f;
}

float CollisionChecker::WeightRate(Collidable& colA, Collidable& colB)
{
	float weightRate = static_cast<float>(colB.GetWeight()) / (static_cast<float>(colA.GetWeight()) + static_cast<float>(colB.GetWeight())); // 球体が受ける移動量の割合

	// もしAかBどちらかがstaticなら、そいつは動かずに
	// 動く方にすべてを押し付ける
	if (colA.IsStatic())
	{
		weightRate = 0.0f;
	}
	else if (colB.IsStatic())
	{
		weightRate = 1.0f;
	}
	// どっちもstaticならもう動くな
	if (colA.IsStatic() && colB.IsStatic())
	{
		colA.SetVel(Vector3::Zero());
		colB.SetVel(Vector3::Zero());
	}

	return weightRate;
}

bool CollisionChecker::CheckHitSS(const Collidable& colA, const Collidable& colB)
{
	auto& sphereColA = static_cast<SphereCollider&>(colA.GetCol());
	auto& sphereColB = static_cast<SphereCollider&>(colB.GetCol());

	// 移動後の位置を調べる
	const auto nextA = colA.GetPos() + colA.GetVel();
	const auto nextB = colB.GetPos() + colB.GetVel();

	const auto radiusSum = sphereColA.GetRadius() + sphereColB.GetRadius();

	return (nextA - nextB).SqrMagnitude() < radiusSum * radiusSum;
}

void CollisionChecker::FixMoveSS(Collidable& colA, Collidable& colB)
{
	// 移動後の位置
	const auto nextA = colA.GetPos() + colA.GetVel();
	const auto nextB = colB.GetPos() + colB.GetVel();

	auto& sphereColA = static_cast<SphereCollider&>(colA.GetCol());
	auto& sphereColB = static_cast<SphereCollider&>(colB.GetCol());

	const auto radiusSum = sphereColA.GetRadius() + sphereColB.GetRadius();

	const auto atoBN = (nextB - nextA).GetNormalize();

	// めり込んだ分離れる
	const float overlapLength = radiusSum - (nextA - nextB).Magnitude();

	const Vector3 overlap = atoBN * overlapLength;

	const auto weightRate = WeightRate(colA, colB);

	// 算出した値を反映
	colA.AddVel(-overlap * weightRate);
	colB.AddVel(overlap * (1 - weightRate));
}

MV1_COLL_RESULT_POLY_DIM CollisionChecker::CheckHitMS(Collidable& mCol, Collidable& sCol)
{
	MeshCollider& mesh = static_cast<MeshCollider&>(mCol.GetCol());
	SphereCollider& sphere = static_cast<SphereCollider&>(sCol.GetCol());

	const Vector3 sphereNextPos = sphere.GetPos() + sCol.GetVel();

	return MV1CollCheck_Sphere(mesh.GetModelHadle(), mesh.GetCollisionFrameIndex(), sphereNextPos, sphere.GetRadius());
}

void CollisionChecker::FixMoveMS(Collidable& mCol, Collidable& sCol, DxLib::tagMV1_COLL_RESULT_POLY_DIM hitData)
{
	SphereCollider& sphere = static_cast<SphereCollider&>(sCol.GetCol());
	const Vector3 sphereNextPos = sphere.GetPos() + sCol.GetVel();

	// 一番最初の当たったポリゴンのみに対して押し戻す
	auto aPolygon = hitData.Dim[0];

	const Vector3 normal = aPolygon.Normal;
	// 三つのうち一つの適当な頂点
	const Vector3 aVertexPos = aPolygon.Position[0];
	const Vector3 vertexToSphere = sphereNextPos - aVertexPos;

	const float hitLength = abs(normal.Dot(vertexToSphere)) / normal.Magnitude();

	const Vector3 overlap = normal * (sphere.GetRadius() - hitLength);

	const float weightRate = WeightRate(mCol, sCol);

	mCol.AddVel(-overlap * weightRate);
	sCol.AddVel(overlap * (1.0f - weightRate));
}

DxLib::tagMV1_COLL_RESULT_POLY_DIM CollisionChecker::CheckHitMC(Collidable& mCol, Collidable& cCol)
{
	MeshCollider& mesh = static_cast<MeshCollider&>(mCol.GetCol());
	CapsuleCollider& capsule = static_cast<CapsuleCollider&>(cCol.GetCol());

	const Vector3 nextStartPos = capsule.StartPos() + cCol.GetVel();
	const Vector3 nextEndPos = capsule.EndPos() + cCol.GetVel();

	auto hitResult = MV1CollCheck_Capsule(mesh.GetModelHadle(), mesh.GetCollisionFrameIndex(), nextStartPos, nextEndPos, capsule.GetRadius());

	return hitResult;
}

std::list<int> CollisionChecker::FixMoveMC(Collidable& mCol, Collidable& cCol, DxLib::tagMV1_COLL_RESULT_POLY_DIM hitData)
{
	CapsuleCollider& capsule = static_cast<CapsuleCollider&>(cCol.GetCol());
	MeshCollider& mesh = static_cast<MeshCollider&>(mCol.GetCol());

	const Vector3 nextStartPos = capsule.StartPos() + cCol.GetVel();
	const Vector3 nextEndPos = capsule.EndPos() + cCol.GetVel();
	const float weightRate = WeightRate(mCol, cCol);

	// 端に当たったポリゴンのインデックスを覚えて返す
	std::list<int> edgeResult{};

	// 1.平行かそうでないかを調べる
	// 2.平行でないなら、startからendに球体が移動して、ちょうど接している二点を探す
	// 3.法線との内積をとって、表側の点を採用
	// 4.あとはそれがstartなのかendなのかを、なんかいい感じに出して適用

	for (int i = 0; i < hitData.HitNum; ++i)
	{
		MV1_COLL_RESULT_POLY aPolygon = hitData.Dim[i];

		// 当たってない(念のため)
		if (!aPolygon.HitFlag) continue;

		Vector3 normal = aPolygon.Normal;
		Vector3 overlap{};
		// まず端判定
		// カプセルからポリゴンの法線方向の逆向きに線分をおろしてみて、当たっていないとき、端にいるということ
		auto edgeResultStart = HitCheck_Line_Triangle(nextStartPos, nextStartPos + VScale(aPolygon.Normal, -9999999.9f), aPolygon.Position[0], aPolygon.Position[1], aPolygon.Position[2]);
		auto edgeResultEnd = HitCheck_Line_Triangle(nextEndPos, nextEndPos + VScale(aPolygon.Normal, -9999999.9f), aPolygon.Position[0], aPolygon.Position[1], aPolygon.Position[2]);
		bool isHitEdge = !edgeResultStart.HitFlag && !edgeResultEnd.HitFlag;
		if (isHitEdge)
		{
			edgeResult.emplace_back(i);
			// 端だったら
			// 一番近い線分との押し戻し
			std::array<int, 2> nearestLine{};
			float minLength = FLT_MAX;
			// カプセルに一番近い辺を調べる
			for (int vertex = 0; vertex < 3; ++vertex)
			{
				// 今回辺の相方として採用する頂点
				int anotherVertex = (vertex + 1) % 3;
				float lineMinLength = Segment_Segment_MinLength(aPolygon.Position[vertex], aPolygon.Position[anotherVertex],
					capsule.StartPos(), capsule.EndPos());
				if (lineMinLength < minLength)
				{
					nearestLine[0] = vertex;
					nearestLine[1] = anotherVertex;
					minLength = lineMinLength;
				}
			}
			// その辺との当たり判定
			// なぜか押し戻しを10で割ったらいい感じにガタガタしなくなった
			overlap = CalcCapsuleOverlap(aPolygon.Position[nearestLine[0]], aPolygon.Position[nearestLine[1]], nextStartPos, nextEndPos, capsule.GetRadius(), 0);
			overlap *= kPolygonEdgeOverlapMult;
		}
		else if (abs(capsule.Direction().Dot(normal)) < Geometry::kEpsilon)
		{
			// 平行なら
			// どの点をとっても同じなので端っこを適当に採用
			// あとは球体と面の押し戻し
			const Vector3 aVertexPos = aPolygon.Position[0];
			const Vector3 vertexToSphere = nextStartPos - aVertexPos;

			const float hitLength = abs(normal.Dot(vertexToSphere)) / normal.Magnitude();

			overlap = normal * (capsule.GetRadius() - hitLength);
		}
		else
		{
			// 端でも平行でもないなら
			// 線分と面の当たり判定
			
			// 近い方の端点を出す
			// 適当な頂点からの法線方向への射影で求まる
			Vector3 aVertex = aPolygon.Position[0];
			float nextStartDist = (nextStartPos - aVertex).Dot(normal);
			float nextEndDist = (nextEndPos - aVertex).Dot(normal);

			if (nextStartDist < nextEndDist)
			{
				// 始点がポリゴンに当たらなくなるまで法線方向に押し戻し
				overlap = normal * (-nextStartDist + capsule.GetRadius());
			}
			else
			{
				// 終点がポリゴンに当たらなくなるまで法線方向に押し戻し
				overlap = normal * (-nextEndDist + capsule.GetRadius());
			}
		}

		mCol.AddPushBack(-overlap * weightRate);
		cCol.AddPushBack(overlap * (1.0f - weightRate));

		if (!isHitEdge)
		{
			// カプセルの速度から、当たったポリゴンの法線方向の成分を消す
			// そして現れる謎の係数
			cCol.AddVel(-cCol.GetRigid().GetVelNoTimeScale().Projection(normal) * kPolygonPushBackVelMult);
		}
	}

	return edgeResult;
}

bool CollisionChecker::CheckHitCS(const Collidable& cCol, const Collidable& sCol)
{
	auto& sphereCol = static_cast<SphereCollider&>(sCol.GetCol());
	auto& capsuleCol = static_cast<CapsuleCollider&>(cCol.GetCol());

	// 球の中心とカプセル線分との最近接点を出す

	const Vector3 sphereNextPos = sphereCol.GetPos() + sCol.GetVel();
	const Vector3 capsuleNextStartPos = capsuleCol.StartPos() + cCol.GetVel();
	const Vector3 capsuleNextEndPos = capsuleCol.EndPos() + cCol.GetVel();

	const float radiusSum = sphereCol.GetRadius() + capsuleCol.GetRadius();

	const Vector3& nearestPos = Geometry::PointSegmentNearestPos(sphereNextPos, capsuleNextStartPos, capsuleNextEndPos);

	// 球の中心→最近接点がそれぞれの半径の合計より短ければ当たってる
	return (nearestPos - sphereNextPos).SqrMagnitude() < radiusSum * radiusSum;
}

void CollisionChecker::FixMoveCS(Collidable& cCol, Collidable& sCol)
{
	// 当たらない位置まで速度を補正


	auto& sphereCol = static_cast<SphereCollider&>(sCol.GetCol());
	auto& capsuleCol = static_cast<CapsuleCollider&>(cCol.GetCol());

	// 球の中心とカプセル線分との最近接点をもう一回出す

	const Vector3 sphereNextPos = sphereCol.GetPos() + sCol.GetVel();
	const Vector3 capsuleNextStartPos = capsuleCol.StartPos() + cCol.GetVel();

	const Vector3 startToSphere = sphereNextPos - capsuleNextStartPos;
	const Vector3 capsuleDir = capsuleCol.Direction(); // 向きは移動量を含んでも変わらんだろ

	float projection = startToSphere.Dot(capsuleDir);

	// projectionを線分の長さまでに制限
	projection = std::clamp(projection, 0.0f, capsuleCol.Length());

	const Vector3 nearestPosOnLine = capsuleNextStartPos + capsuleDir * projection;

	// めり込んでいるベクトルがほしい

	auto sphereToNearest = nearestPosOnLine - sphereNextPos;
	auto sphereToNearestN = sphereToNearest.GetNormalize();

	auto sphereToNearestLength = sphereToNearest.Magnitude();

	auto radiusSum = capsuleCol.GetRadius() + sphereCol.GetRadius();

	auto diff = radiusSum - sphereToNearestLength;

	const Vector3 overlap = sphereToNearestN * diff;

	DrawLine3D({0,0,0}, overlap, 0xff0000);
	DrawSphere3D(nearestPosOnLine, 10, 10, 0xffffff, 0xffffff, true);

	// めり込んだベクトルを、それぞれの重さの比率で分配

	float weightRate = static_cast<float>(cCol.GetWeight()) / (static_cast<float>(cCol.GetWeight()) + static_cast<float>(sCol.GetWeight())); // 球体が受ける移動量の割合

	// もしAかBどちらかがstaticなら、そいつは動かずに
	// 動く方にすべてを押し付ける
	if (cCol.IsStatic())
	{
		weightRate = 1.0f;
	}
	else if (sCol.IsStatic())
	{
		weightRate = 0.0f;
	}
	// どっちもstaticならもう動くな
	if (cCol.IsStatic() && sCol.IsStatic())
	{
		cCol.SetVel(Vector3::Zero());
		sCol.SetVel(Vector3::Zero());
		return;
	}

	cCol.AddVel(overlap * (1.0f - weightRate));
	sCol.AddVel(-overlap * weightRate);

}

bool CollisionChecker::CheckHitCC(const Collidable& colA, const Collidable& colB)
{
	auto& cColA = static_cast<CapsuleCollider&>(colA.GetCol());
	auto& cColB = static_cast<CapsuleCollider&>(colB.GetCol());

	auto minPos = Geometry::CalcLineMinPos(cColA.StartPos() + colA.GetVel(), cColA.EndPos() + colA.GetVel(),
		cColB.StartPos() + colB.GetVel(), cColB.EndPos() + colB.GetVel());

	float radSum = cColA.GetRadius() + cColB.GetRadius();

	// 最も近づいている場所がそれぞれの半径より小さかったら当たっている
	return (minPos[0] - minPos[1]).SqrMagnitude() < radSum * radSum;

	// DxLibを使わせていただく
	// return HitCheck_Capsule_Capsule(cColA.StartPos() + velA, cColA.EndPos() + velA, cColA.GetRadius(), cColB.StartPos() + velB, cColB.EndPos() + velB, cColB.GetRadius());
}

void CollisionChecker::FixMoveCC(Collidable& colA, Collidable& colB)
{
	CapsuleCollider& capsuleA = static_cast<CapsuleCollider&>(colA.GetCol());
	CapsuleCollider& capsuleB = static_cast<CapsuleCollider&>(colB.GetCol());
	const Vector3 overlap = CalcCapsuleOverlap(capsuleA.StartPos() + colA.GetVel(), capsuleA.EndPos() + colA.GetVel(),
		capsuleB.StartPos() + colB.GetVel(), capsuleB.EndPos() + colB.GetVel(), capsuleA.GetRadius(), capsuleB.GetRadius());

	// 重さ分配して押し戻し
	float weightRate = WeightRate(colA, colB);

	colA.AddVel(-overlap * weightRate);
	colB.AddVel(overlap * (1.0f - weightRate));
}

bool CollisionChecker::CheckIsGround(DxLib::tagMV1_COLL_RESULT_POLY_DIM& hitData)
{
	bool result = false;

	for (int i = 0; i < hitData.HitNum; ++i)
	{
		MV1_COLL_RESULT_POLY aPolygon = hitData.Dim[i];
		// もうちょっと軽くできるかも
		result |= acosf(Vector3(aPolygon.Normal).Dot(Vector3::Up())) < kFloorThreshold;
	}
	return result;
}

bool CollisionChecker::CheckIsGround(DxLib::tagMV1_COLL_RESULT_POLY_DIM& hitData, std::list<int> ignoreIndex)
{
	bool result = false;

	for (int i = 0; i < hitData.HitNum; ++i)
	{
		// 無視リストに適合した
		if (std::find(ignoreIndex.begin(), ignoreIndex.end(), i) != ignoreIndex.end()) continue;

		MV1_COLL_RESULT_POLY aPolygon = hitData.Dim[i];
		// もうちょっと軽くできるかも
		result |= acosf(Vector3(aPolygon.Normal).Dot(Vector3::Up())) < kFloorThreshold;
	}
	return result;
}

bool CollisionChecker::CheckIsGround(DxLib::tagMV1_COLL_RESULT_POLY& polygon)
{
	// もうちょっと軽くできるかも
	return acosf(Vector3(polygon.Normal).Dot(Vector3::Up())) < kFloorThreshold;
}

Vector3 CollisionChecker::GetGroundNormal(const Vector3& startPos, const Collidable& mCol)
{
	constexpr float kEndOffset = 999999.0f;
	const Vector3 endPos = { startPos.x, startPos.y - kEndOffset, startPos.z };

	MeshCollider& mesh = static_cast<MeshCollider&>(mCol.GetCol());

	auto hitResult = MV1CollCheck_Line(mesh.GetModelHadle(), mesh.GetCollisionFrameIndex(), startPos, endPos);
	// たとえ当たっていたとしても床判定に合格していなければ法線を適用しない
	if (hitResult.HitFlag && CheckIsGround(hitResult))
	{
		return hitResult.Normal;
	}
	else
	{
		return Vector3::Zero();
	}
}

Vector3 CollisionChecker::CalcPolyHitPos(DxLib::tagMV1_COLL_RESULT_POLY& polygon)
{
	auto vertices = polygon.Position;
	auto hitWeight = polygon.PositionWeight;
	return VAdd(VAdd(VScale(vertices[0], hitWeight[0]),VScale(vertices[1], hitWeight[1])), VScale(vertices[2], hitWeight[2]));
}

Vector3 CollisionChecker::CalcCapsuleOverlap(const Vector3& startA, const Vector3& endA, const Vector3& startB, const Vector3& endB, const float radiusA, const float radiusB)
{
	// 線分の最近接点を求める
	auto minPos = Geometry::CalcLineMinPos(startA, endA, startB, endB);

	// 後は球体の押し戻しと同じ
	// めり込んでいるベクトルがほしい

	// A→Bの方向
	const Vector3 nearestPosDiff = minPos[1] - minPos[0];
	const Vector3 nearestPosDiffN = nearestPosDiff.GetNormalize();

	const float radiusSum = radiusA + radiusB;
	const float rerativeLength = nearestPosDiff.Magnitude();
	const float diff = radiusSum - rerativeLength;

	return nearestPosDiffN * diff;
}
