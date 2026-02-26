#include "Physics.h"
#include "Collidable.h"
#include "Collider/Collider3D.h"
#include "Collider/CollisionChecker.h"
#include "Collider/MeshCollider.h"
#include "Collider/SphereCollider.h"
#include "MyLibrary/Actor/Actor.h"
#include "MyLibrary/Time/TimeScale.h"
#include "MyLibrary/Geometry/Geometry.h"

#include "Rigid.h"
#include <algorithm>
#include <DxLib.h>
#include <iostream>

namespace
{
	// 重力は定数
	const Vector3 kGravity = { 0, -0.8f, 0 };

	constexpr int kCheckLoopMax = 1;
}

void Physics::Init()
{
}

void Physics::Update(std::vector<std::shared_ptr<Actor>> actorList)
{
	// 重力
	Gravity(actorList);

	CheckHit(actorList);

	SendOnCollision();
}

void Physics::CheckHit(std::vector<std::shared_ptr<Actor>>& actorList)
{
	bool isHit = true;
	int loopCount = 0;

	int debugCount = 0;

	// 全部のIsGroundをfalseに
	for (auto& actor : actorList)
	{
		actor->GetCol().SetIsGround(false);
	}

	// 当たらなくなるか、基底の回数ループするまで処理を継続
	while (isHit && loopCount < kCheckLoopMax)
	{
		isHit = false;
		
		size_t listSize = actorList.size();

		for (size_t i = 0; i < listSize; ++i)
		{
			auto& actA = actorList[i];

			// 有効でないコライダーは無視
			if (!actA->GetCol().IsValid()) continue;
			if (!actA->CanCollide()) continue;

			const Vector3 posA = actA->GetPos();

			for (size_t j = i + 1; j < listSize; ++j)
			{
				auto& actB = actorList[j];

				// 当たり判定を無視するかどうかを決定する

				if (!actB->GetCol().IsValid()) continue;
				if (!actB->CanCollide()) continue;

				Collidable& colA = actA->GetCollidable();
				Collidable& colB = actB->GetCollidable();

				const ColKind3D colKindA = colA.GetColKind();
				const ColKind3D colKindB = colB.GetColKind();

				// すり抜けるかどうか
				const bool skipPushBack = colA.IsThrough() || colB.IsThrough();
				bool hitResult = false;

				// 二つのColliderの種類に応じた当たり判定関数を呼ぶ
				if (colKindA == ColKind3D::kSphere && colKindB == ColKind3D::kSphere)
				{
					hitResult = CollisionChecker::CheckHitSS(colA, colB);

					if (hitResult)
					{
						// 押し戻しする
						// 透過設定を確認して、どちらも不透過なら押し戻し
						if (!skipPushBack)
						{
							// 押し戻し
							CollisionChecker::FixMoveSS(colA, colB);
						}
					}
				}
				else if (colKindA == ColKind3D::kPolygon && colKindB == ColKind3D::kSphere)
				{
					MV1_COLL_RESULT_POLY_DIM polyHit = CollisionChecker::CheckHitMS(colA, colB);
					hitResult = polyHit.HitNum;

					if (hitResult)
					{
						// 押し戻し
						if (!skipPushBack)
						{
							CollisionChecker::FixMoveMS(colA, colB, polyHit);

							// 当たったポリゴンの角度に応じて着地しているかどうかを設定
							colB.GetCol().SetIsGround(colB.GetCol().IsGround() || CollisionChecker::CheckIsGround(polyHit));

							// 接地していたら
							if (colB.GetCol().IsGround())
							{
								const Vector3 groundNormal = CollisionChecker::GetGroundNormal(colB.GetPos(), colA);
								// このメッシュに対してプレイヤーが参照できる地面ポリゴンがある時
								if (groundNormal.SqrMagnitude() > Geometry::kEpsilon)
								{
									// 地面の法線を渡す
									colB.GetCol().SetGroundNormal(groundNormal);
								}
							}
						}
					}

					MV1CollResultPolyDimTerminate(polyHit);
				}
				else if (colKindA == ColKind3D::kCapsule && colKindB == ColKind3D::kSphere)
				{
					hitResult = CollisionChecker::CheckHitCS(colA, colB);
					if (hitResult)
					{
						// 押し戻し
						if (!skipPushBack)
						{
							CollisionChecker::FixMoveCS(colA, colB);
						}
					}
				}
				else if (colKindA == ColKind3D::kCapsule && colKindB == ColKind3D::kCapsule)
				{
					++debugCount;

					hitResult = CollisionChecker::CheckHitCC(colA, colB);
					if (hitResult)
					{
						if (!skipPushBack)
						{
							CollisionChecker::FixMoveCC(colA, colB);
						}
					}
				}
				else if (colKindA == ColKind3D::kPolygon && colKindB == ColKind3D::kCapsule)
				{
					MV1_COLL_RESULT_POLY_DIM polyHit = CollisionChecker::CheckHitMC(colA, colB);
					hitResult = polyHit.HitNum;

					if (hitResult)
					{
						if (!skipPushBack)
						{
							auto edgeIndex = CollisionChecker::FixMoveMC(colA, colB, polyHit);

							// 当たったポリゴンの角度に応じて着地しているかどうかを設定
							colB.GetCol().SetIsGround(colB.GetCol().IsGround() || CollisionChecker::CheckIsGround(polyHit, edgeIndex));

							// 接地していたら
							if (colB.GetCol().IsGround())
							{
								const Vector3 groundNormal = CollisionChecker::GetGroundNormal(colB.GetPos(), colA);
								// このメッシュに対してプレイヤーが参照できる地面ポリゴンがある時
								if (groundNormal.SqrMagnitude() > Geometry::kEpsilon)
								{
									// 地面の法線を渡す
									colB.GetCol().SetGroundNormal(groundNormal);
								}
							}
						}
					}

					MV1CollResultPolyDimTerminate(polyHit);
				}
				// 逆パターン
				// 冗長上等
				else if (colKindA == ColKind3D::kSphere && colKindB == ColKind3D::kCapsule)
				{
					hitResult = CollisionChecker::CheckHitCS(colB, colA);
					if (hitResult)
					{
						// 押し戻し
						if (!skipPushBack)
						{
							CollisionChecker::FixMoveCS(colB, colA);
						}
					}
				}
				else if (colKindA == ColKind3D::kSphere && colKindB == ColKind3D::kPolygon)
				{
					MV1_COLL_RESULT_POLY_DIM polyHit = CollisionChecker::CheckHitMS(colB, colA);
					hitResult = polyHit.HitNum;

					if (hitResult)
					{
						// 押し戻し
						if (!skipPushBack)
						{
							CollisionChecker::FixMoveMS(colB, colA, polyHit);

							// 当たったポリゴンの角度に応じて着地しているかどうかを設定
							colA.GetCol().SetIsGround(colA.GetCol().IsGround() || CollisionChecker::CheckIsGround(polyHit));

							// 接地していたら
							if (colA.GetCol().IsGround())
							{
								const Vector3 groundNormal = CollisionChecker::GetGroundNormal(colA.GetPos(), colB);
								// このメッシュに対してプレイヤーが参照できる地面ポリゴンがある時
								if (groundNormal.SqrMagnitude() > Geometry::kEpsilon)
								{
									// 地面の法線を渡す
									colA.GetCol().SetGroundNormal(groundNormal);
								}
							}
						}
					}

					MV1CollResultPolyDimTerminate(polyHit);
				}
				else if (colKindA == ColKind3D::kCapsule && colKindB == ColKind3D::kPolygon)
				{
					MV1_COLL_RESULT_POLY_DIM polyHit = CollisionChecker::CheckHitMC(colB, colA);
					hitResult = polyHit.HitNum;

					if (hitResult)
					{
						if (!skipPushBack)
						{
							auto edgeIndex = CollisionChecker::FixMoveMC(colB, colA, polyHit);

							// 当たったポリゴンの角度に応じて着地しているかどうかを設定
							colA.GetCol().SetIsGround(colA.GetCol().IsGround() || CollisionChecker::CheckIsGround(polyHit, edgeIndex));

							// 接地していたら
							if (colA.GetCol().IsGround())
							{
								const Vector3 groundNormal = CollisionChecker::GetGroundNormal(colA.GetPos(), colB);
								// このメッシュに対してプレイヤーが参照できる地面ポリゴンがある時
								if (groundNormal.SqrMagnitude() > Geometry::kEpsilon)
								{
									// 地面の法線を渡す
									colA.GetCol().SetGroundNormal(groundNormal);
								}
							}
						}
					}

					MV1CollResultPolyDimTerminate(polyHit);
				}

				// 他の当たり判定を増やしたいときはここにelse ifでつなげる

				if (hitResult)
				{
					AddOnCollisionMessage({actA, actB});
					AddOnCollisionMessage({actB, actA});
				}

				// トリガーなら繰り返し処理する必要はない
				isHit |= hitResult && !skipPushBack;
			}
		}
		++loopCount;
	}
}

void Physics::SendOnCollision()
{
	for (auto& enterMessage : m_enterMessageList)
	{
		enterMessage.hitActor->OnCollisionEnter(enterMessage.other);
	}

	for (auto& stayMessage : m_stayMessageList)
	{
		stayMessage.hitActor->OnCollisionStay(stayMessage.other);
	}

	// 前に当たっていて、今当たっていない→exit
	for (auto& beforeMessage : m_beforeCollisionMessageList)
	{
		bool isExit = true;
		for (auto& enterMessage : m_enterMessageList)
		{
			if (beforeMessage == enterMessage)
			{
				isExit = false;
				break;
			}
		}
		for (auto& stayMessage : m_stayMessageList)
		{
			if (beforeMessage == stayMessage)
			{
				isExit = false;
				break;
			}
		}
		if (isExit)
		{
			beforeMessage.hitActor->OnCollisionExit(beforeMessage.other);
		}
	}

	m_beforeCollisionMessageList.clear();

	// enterとstayをまとめてbeforeに入れる
	// その方が扱いやすい
	std::copy(m_enterMessageList.begin(), m_enterMessageList.end(), std::back_inserter(m_stayMessageList));
	std::copy(m_stayMessageList.begin(), m_stayMessageList.end(), std::back_inserter(m_beforeCollisionMessageList));

	m_enterMessageList.clear();
	m_stayMessageList.clear();
}

void Physics::AddOnCollisionMessage(const OnCollisionMessage& message)
{
	bool isBeforeSend = false;

	// 前のフレームに送られていたらstay
	for (auto& beforeMessage : m_beforeCollisionMessageList)
	{
		isBeforeSend |= (beforeMessage == message);
	}

	if (isBeforeSend)
	{
		// の前にすでに送られているかチェック
		for (auto& stay : m_stayMessageList)
		{
			if (stay == message) return;
		}

		m_stayMessageList.emplace_back(message);
	}
	else
	{
		// すでに送られているかチェック
		for (auto& enter : m_enterMessageList)
		{
			if (enter == message) return;
		}

		m_enterMessageList.emplace_back(message);
	}
}

void Physics::DrawColRange(const std::vector<std::shared_ptr<Actor>>& actorList) const
{
	// Colliderの描画関数を呼ぶ それだけ
	for (auto& actor : actorList)
	{
		if (!actor->CanCollide() || !actor->HasCol()) continue;
		actor->GetCol().Draw();
	}
}

void Physics::Gravity(std::vector<std::shared_ptr<Actor>>& actorList)
{
	for (auto& actor : actorList)
	{
		// 持っていない可能性がある
		if (!actor->CanCollide() || !actor->HasRigid()) continue;
		// staticのやつは動かさない
		if (actor->GetCol().IsStatic()) continue;
		// 重力を適用しない設定
		if (!actor->GetCollidable().GetRigid().IsUseGravity()) continue;

		auto& rigid = actor->GetRigid();
		Vector3 correctedGravity = kGravity * rigid.GetGravityMagnification() * TimeScale::GetInstance().GetTimeScale();
		rigid.AddVel(correctedGravity);
	}
}
