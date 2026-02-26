#include "PlayerAttackState.h"

#include "MyLibrary/Core/Input.h"
#include "MyLibrary/CSV/CSVLoader.h"
#include "MyLibrary/CSV/CSVBaseData.h"
#include "MyLibrary/Camera/Camera.h"
#include "MyLibrary/Geometry/Geometry.h"
#include "MyLibrary/Physics/Rigid.h"
#include "MyLibrary/Camera/CameraController.h"
#include "MyLibrary/Sound/SoundManager.h"

#include "Project/Enemy/Enemy.h"

#include "Player.h"
#include "PlayerSword.h"
#include "PlayerDash.h"
#include "PlayerIdle.h"
#include "PlayerFall.h"
#include "PlayerJump.h"
#include "PlayerDodge.h"
#include "PlayerLanding.h"

#include <cassert>
#include <fstream>
#include <sstream>
#include <DxLib.h>

namespace
{
	// 攻撃対象にできる向きの最大値
	constexpr float kTargetableDeg = 50.0f;

	// 突進攻撃になる距離
	constexpr float kGroundChargeDistThreshold = 100000.0f;
	constexpr float kAirChargeDistThreshold = 100000.0f;

	constexpr float kDodgeAttackColBonusOffset = 5.0f;

	// 追尾の力にかける係数
	constexpr float kHomingMoveSpeed = 3.0f;
}

PlayerAttackState::PlayerAttackState()
{
	m_isSkillAttack = true;
}

PlayerAttackState::PlayerAttackState(const std::string& attackKind)
{
	// 攻撃が設定されていない
	if (attackKind == "")
	{
		assert(false && "攻撃の種類が設定されていません");
		return;
	}

	// 名前を覚えておく
	// 特に何も派生しない場合、この攻撃が実行される
	m_attackKind = attackKind;
}

void PlayerAttackState::OnEntry()
{
	if (m_parent.expired()) return;
	auto player = m_parent.lock();

	// プレイヤーと敵との距離を測って出す技を決める
	Input& input = Input::GetInstance();

	// 空中攻撃とかで使う
	// 上昇している成分をカット
	m_beforeAttackVel = m_parent.lock()->GetVel();
	m_beforeAttackVel.y = std::min(m_beforeAttackVel.y, 0.0f);

	InitEvent();
	InitAttackFucntions();

	SerchTargetEnemy();

	// もし攻撃対象がいるなら
	if (!m_targetEnemy.expired())
	{
		// 移動方向を設定
		const Vector3 playerToEnemy = (m_targetEnemy.lock()->GetPos() - m_parent.lock()->GetPos()).GetNormalize();

		// 敵の横幅分移動量を減らす
		const Vector3 enemyColOffset = playerToEnemy.XZ().GetNormalize() * (m_targetEnemy.lock()->GetColRadius() + m_parent.lock()->GetColRadius());
		m_moveVec = (playerToEnemy - enemyColOffset).GetNormalize();
		m_moveVec = playerToEnemy;

		// 敵にターゲットしてると連絡
		m_targetEnemy.lock()->Targeted();
	}

	// スキル攻撃なら
	if (m_isSkillAttack)
	{
		// 現在の状況に応じた特殊な攻撃に遷移
		m_attackKind = DecideSkillKind();
	}
	
	// 攻撃データから該当するものを抜き取る
	m_attackData = std::make_shared<PlayerAttackData>(m_parent.lock()->GetAttackBaseData(), m_attackKind);

	// アニメーション
	m_parent.lock()->ChangeAnimation(m_attackData->m_animName, false);

	// 入力方向に向いてもらう
	const Vector2 inputDir = Input::GetInstance().GetLeftInputAxis();
	const Vector3 correctedDir = m_parent.lock()->GetCamera().lock()->RotateVecToCameraDirXZ({inputDir.x, 0.0f, -inputDir.y}, Vector3::Foward());
	m_parent.lock()->RotateVecXZ(correctedDir);

	// 敵がいたらその方向に向きを上書き
	RotateTowardsEnemy();

	// 今ある余分な速度を0にする
	m_parent.lock()->GetRigid().Stop();

	// その攻撃個別の初期化処理
	if (m_attackInits.contains(m_attackData->m_attackName))
	{
		m_attackInits[m_attackData->m_attackName]();
	}
}

void PlayerAttackState::OnUpdate()
{
	if (m_parent.expired()) return;

	// その攻撃個別の処理
	if (m_attackUpdates.contains(m_attackData->m_attackName))
	{
		bool isTransitioned = m_attackUpdates[m_attackData->m_attackName]();
		// 状態遷移したなら即returnせねば
		if (isTransitioned) return;
	}

	// アニメーションが終わったとき
	if (m_parent.lock()->IsAnimEnd())
	{
		// 地上か空中かの待機状態になる
		if (!m_parent.lock()->IsFall())
		{
			m_machine.lock()->ChangeState(std::make_shared<PlayerIdle>());
			return;
		}
		else
		{
			m_machine.lock()->ChangeState(std::make_shared<PlayerFall>());
			return;
		}
	}

	// 移動処理
	AttackMove();
}

void PlayerAttackState::OnLeave()
{
	if (m_parent.expired()) return;

	m_parent.lock()->DisableSwordCol();

	m_parent.lock()->SetAirDragDefault();

	// 敵のターゲット解除
	if (m_targetEnemy.expired()) return;
	m_targetEnemy.lock()->Untarget();
}

void PlayerAttackState::InitEvent()
{
	// 攻撃判定出すイベント
	auto attackEvent = std::make_shared<StateEvent<Player>>();
	attackEvent->AddCondition([&]() { return m_tick > m_attackData->m_startAttackFrame; }, ConditionType::OR);
	attackEvent->SetEvent([&]() {m_parent.lock()->EnableSwordCol(m_attackData->GetSwordParam()); });
	AddEvent(attackEvent);

	// 攻撃判定消すイベント
	auto disableAttackEvent = std::make_shared<StateEvent<Player>>();
	disableAttackEvent->AddCondition([&]() { return m_tick > m_attackData->m_startAttackFrame + m_attackData->m_swordAttackDuration; }, ConditionType::OR);
	disableAttackEvent->SetEvent([&]() {m_parent.lock()->DisableSwordCol(); });
	AddEvent(disableAttackEvent);

	// 攻撃入力イベ
	auto comboTypeAhead = std::make_shared<StateEvent<Player>>();
	// これは条件二つ
	// 先行入力受付可能かつ攻撃が入力されている
	comboTypeAhead->AddCondition([&]() { return m_tick > m_attackData->m_typeAheadTick; }, ConditionType::AND);
	comboTypeAhead->AddCondition([&]() { return m_parent.lock()->IsTrigger("Attack"); }, ConditionType::AND);
	comboTypeAhead->SetEvent([&]() {m_isTypeAhead = true; });
	AddEvent(comboTypeAhead);

	// 攻撃遷移イベ
	auto comboEvent = std::make_shared<StateEvent<Player>>();
	comboEvent->AddCondition([&]() {return m_isTypeAhead; }, ConditionType::AND);
	comboEvent->AddCondition([&]() {return CanAttackTransition(); }, ConditionType::AND);
	comboEvent->SetEvent([&]() { m_machine.lock()->ChangeState(std::make_shared<PlayerAttackState>(m_attackData->m_conboKind)); });
	AddEvent(comboEvent);

	// 長押し攻撃遷移イベ
	auto holdAttack = std::make_shared<StateEvent<Player>>();
	holdAttack->AddCondition([&]() {return CanAttackTransition(); }, ConditionType::AND);
	holdAttack->AddCondition([&]() {return m_parent.lock()->IsSkillAttack(); }, ConditionType::AND);
	holdAttack->SetEvent([&]() { m_machine.lock()->ChangeState(std::make_shared<PlayerAttackState>()); });
	AddEvent(holdAttack);

	// 移動遷移イベ
	auto moveEvent = std::make_shared<StateEvent<Player>>();
	moveEvent->AddCondition([&]() { return m_parent.lock()->IsMove(); }, ConditionType::AND);
	moveEvent->AddCondition([&]() { return CanMoveTransition(); }, ConditionType::AND);
	moveEvent->SetEvent([&]() { m_machine.lock()->ChangeState(std::make_shared<PlayerDash>()); });
	AddEvent(moveEvent);

	// ジャンプイベ
	// 地面についているときのみ
	auto jumpEvent = std::make_shared<StateEvent<Player>>();
	jumpEvent->AddCondition([&]() { return m_tick > m_attackData->m_otherTransitionTick; }, ConditionType::AND);
	jumpEvent->AddCondition([&]() { return m_parent.lock()->IsGround(); }, ConditionType::AND);
	jumpEvent->AddCondition([&]() { return m_parent.lock()->IsTrigger("Jump"); }, ConditionType::AND);
	jumpEvent->SetEvent([&]() {m_machine.lock()->ChangeState(std::make_shared<PlayerJump>()); });
	AddEvent(jumpEvent);

	// 回避
	auto dodgeEvent = std::make_shared<StateEvent<Player>>();
	dodgeEvent->AddCondition([&]() { return m_tick > m_attackData->m_otherTransitionTick; }, ConditionType::AND);
	dodgeEvent->AddCondition([&]() { return m_parent.lock()->IsTrigger("Dodge"); }, ConditionType::AND);
	dodgeEvent->SetEvent([&]() {m_machine.lock()->ChangeState(std::make_shared<PlayerDodge>()); });
	AddEvent(dodgeEvent);
}

void PlayerAttackState::InitAttackFucntions()
{
	m_attackInits["Air1"] =
		[&]()
		{
			AirAttackInit();
		};
	m_attackInits["Air2"] =
		[&]()
		{
			AirAttackInit();
		};
	m_attackInits["Air3"] =
		[&]()
		{
			AirAttackInit();
		};
	m_attackInits["Air4"] =
		[&]()
		{
			AirAttackInit();
		};
	m_attackInits["AirChargeStart"] =
		[&]()
		{
			AirAttackInit();
		};
	m_attackInits["AirChargeEnd"] =
		[&]()
		{
			AirAttackInit();
		};

	m_attackUpdates["FallAttackStart"] =
		[&]()
		{
			// アニメーションが終わったらLoopに移行
			if (m_parent.lock()->IsAnimEnd())
			{
				m_machine.lock()->ChangeState(std::make_shared<PlayerAttackState>("FallAttackLoop"));
				return true;
			}

			return false;
		};
	m_attackUpdates["FallAttackLoop"] =
		[&]()
		{
			// 地面に当たったらEndへ
			if (m_parent.lock()->IsGround())
			{
				m_machine.lock()->ChangeState(std::make_shared<PlayerAttackState>("FallAttackEnd"));
				return true;
			}

			return false;
		};
	// 落下攻撃着地時、カメラ振動
	m_attackUpdates["FallAttackEnd"] =
		[&]()
		{
			if (m_tick < 2.0f)
			{
				m_parent.lock()->GetCamera().lock()->SetShake(5, 50);
			}

			return false;
		};
	m_attackUpdates["Air1"] =
		[&]()
		{
			return AirAttackUpdate();
		};
	m_attackUpdates["Air2"] =
		[&]()
		{
			return AirAttackUpdate();
		};
	m_attackUpdates["Air3"] =
		[&]()
		{
			return AirAttackUpdate();
		};
	m_attackUpdates["Air4"] =
		[&]()
		{
			return AirAttackUpdate();
		};
	m_attackUpdates["GroundChargeStart"] =
		[&]()
		{
			// 敵と接触したら or 一定時間経過したら
			// フィニッシュ攻撃に遷移
			if (m_parent.lock()->IsCollideEnemy() || m_tick > m_attackData->m_comboTick)
			{
				m_machine.lock()->ChangeState(std::make_shared<PlayerAttackState>("GroundChargeEnd"));
				return true;
			}

			return false;
		};
	m_attackUpdates["AirChargeStart"] =
		[&]()
		{
			// この間に地面についたら遷移する
			if (AirAttackUpdate()) return true;

			// 敵と接触したら or 一定時間経過したら
			// フィニッシュ攻撃に遷移
			if (m_parent.lock()->IsCollideEnemy() || m_tick > m_attackData->m_comboTick)
			{
				m_machine.lock()->ChangeState(std::make_shared<PlayerAttackState>("AirChargeEnd"));
				return true;
			}

			return false;
		};
	m_attackUpdates["AirChargeEnd"] =
		[&]()
		{
			return AirAttackUpdate();
		};
	m_attackUpdates["JumpAttack"] =
		[&]()
		{
			// 攻撃が終わったら慣性を消す
			if (m_tick > m_attackData->m_moveStart + m_attackData->m_moveDuration)
			{
				m_parent.lock()->SetAirDrag(0.1f);
			}

			return false;
		};
	m_attackUpdates["DodgeAttack"] =
		[&]()
		{
			// 剣の当たり判定をでかくする
			m_parent.lock()->GetSword().lock()->SetBigSword(m_tick > m_attackData->m_startAttackFrame - kDodgeAttackColBonusOffset && m_tick < m_attackData->m_startAttackFrame + m_attackData->m_swordAttackDuration + kDodgeAttackColBonusOffset);

			return false;
		};
}

void PlayerAttackState::SerchTargetEnemy()
{
	auto player = m_parent.lock();

	// 一定範囲に敵がいるとき
	// ロックオンしてる敵 > 入力している方向にいる敵 > 一番近くの敵 にターゲット
	auto targetableActors = m_parent.lock()->SerchTargetableEnemys();

	// ターゲットが見当たらなかった
	if (targetableActors.empty()) return;

	// ロックオンしているなら
	if (player->IsLockOn())
	{
		// ロックオンしている敵を対象にする
		m_targetEnemy = std::static_pointer_cast<Enemy>(player->GetLockOnActor().lock());
		return;
	}

	// 入力があるなら
	if (player->IsMove())
	{
		// その方向に敵がいるかチェック
		const Vector2 inputAxis = Input::GetInstance().GetLeftInputAxis();
		const Vector3 convertedInputDir = player->GetCamera().lock()->RotateVecToCameraDirXZ({inputAxis.x, 0.0f, -inputAxis.y}, Vector3::Foward());

		float minDot = FLT_MAX;
		std::shared_ptr<Enemy> nearestActor;

		// 敵の位置と内積取って
		// 一定角度以内かつ
		// 一番角度が小さいやつを採用
		for (auto& actor : targetableActors)
		{
			// プレイヤー→敵の方向
			const Vector3 distXZ = actor->GetPos().XZ() - player->GetPos().XZ();
			const float dot = convertedInputDir.GetNormalize().Dot(distXZ.GetNormalize());

			float nya = cosf(acosf(dot));
			if (acosf(dot) > kTargetableDeg * Geometry::kDegToRad)
			{
				continue;
			}

			if (dot < minDot)
			{
				minDot = dot;
				nearestActor = actor;
			}
		}

		m_targetEnemy = nearestActor;
	}
	// 入力がないなら
	else
	{
		float minDist = FLT_MAX;
		// 一番近い敵にターゲット
		for (auto& actor : targetableActors)
		{
			const float distXZ = (actor->GetPos().XZ() - player->GetPos().XZ()).SqrMagnitude();
			if (distXZ < minDist)
			{
				m_targetEnemy = actor;
				minDist = distXZ;
			}
		}
	}
}

void PlayerAttackState::AttackMove()
{
	// 決められたタイミングで実行する
	if (m_tick < m_attackData->m_moveStart || m_tick > m_attackData->m_moveStart + m_attackData->m_moveDuration) return;

	m_isCompleteMove |= m_parent.lock()->IsCollideEnemy();
	// 移動中、敵にあたったら移動を終了(めり込んだりするので)
	if (m_isCompleteMove) return;

	// ターゲットがいるかいないかで処理が分かれる
	if (m_targetEnemy.expired())
	{
		// 対象がいないとき
		// 自分の向きに指定された量移動
		m_parent.lock()->AddVel(VTransformSR(m_attackData->m_moveForce * TimeScale::GetInstance().GetTimeScale(), m_parent.lock()->GetMatrix()));
	}
	else
	{
		// 対象がいるとき
		
		// 追尾属性がある技の時、
		if (m_attackData->m_isHoming)
		{
			// 敵の位置から、自分が移動すべき向きを割り出して移動
			m_parent.lock()->AddVel(m_moveVec * TimeScale::GetInstance().GetTimeScale() * kHomingMoveSpeed);
		}
		else
		{
			// 敵の向きに、技ごとに設定された移動方向で移動
			m_parent.lock()->AddVel(VTransformSR( m_attackData->m_moveForce * TimeScale::GetInstance().GetTimeScale(), m_parent.lock()->GetMatrix()));
		}
	}
}

std::string PlayerAttackState::DecideSkillKind()
{
	// 攻撃対象がいないなら
	if (m_targetEnemy.expired())
	{
		// 空中なら落下攻撃、地上なら切り上げ攻撃
		if (m_parent.lock()->IsGround())
		{
			return "KnockUpAttack";
		}
		else
		{
			return "FallAttackStart";
		}
	}

	auto player = m_parent.lock();
	auto enemy = m_targetEnemy.lock();
	// 敵の当たり判定分を考慮した敵との距離を出す
	const Vector3 enemyToPlayerXZ = player->GetPos().XZ() - enemy->GetPos().XZ();
	const Vector3 enemyColOffset = enemyToPlayerXZ.GetNormalize() * (enemy->GetColRadius() + player->GetColRadius());
	const Vector3 distanceVec = enemyToPlayerXZ - enemyColOffset;

	// 地上同士なら
	if (m_parent.lock()->IsGround() && m_targetEnemy.lock()->IsGround())
	{
		// 水平面で一定以上の距離があるなら
		if (distanceVec.SqrMagnitude() > kGroundChargeDistThreshold)
		{
			// 地上突進
			return "GroundChargeStart";
		}
	}

	// 空中同士なら
	if (!m_parent.lock()->IsGround() && !m_targetEnemy.lock()->IsGround())
	{
		// 一定以上の距離で突進
		if (distanceVec.SqrMagnitude() > kAirChargeDistThreshold)
		{
			// 空中突進
			return "AirChargeStart";
		}
	}

	// 相手が地上にいて、自分が空中にいるとき
	if (m_targetEnemy.lock()->IsGround() && !m_parent.lock()->IsGround())
	{
		// 落下攻撃
		return "FallAttackStart";
	}
	// 相手空中、自分地上
	else if (!m_targetEnemy.lock()->IsGround() && m_parent.lock()->IsGround())
	{
		// 飛び上がる攻撃
		return "JumpAttack";
	}

	// 自分と相手がどちらも地上にいて、相手がブレイクしているとき
	if (player->IsGround() && enemy->IsGround() && enemy->IsBreak())
	{
		return "KnockUpAttack";
	}

	// どれにも当てはまらないとき
	// 空中なら落下攻撃、地上なら切り上げ攻撃
	// ちょっと冗長だな
	if (m_parent.lock()->IsGround())
	{
		return "KnockUpAttack";
	}
	else
	{
		return "FallAttackStart";
	}
}

void PlayerAttackState::AirAttackInit()
{
	// 重力を無効化
	m_parent.lock()->GetRigid().SetUseGravity(false);
}

bool PlayerAttackState::AirAttackUpdate()
{
	// 攻撃が終わったら元の速度を還元
	if (m_tick > m_attackData->m_startAttackFrame + m_attackData->m_swordAttackDuration)
	{
		// 重力を有効化
		m_parent.lock()->GetRigid().SetUseGravity(true);

		m_parent.lock()->SetVel(m_beforeAttackVel);
	}

	// 地上についたら着地モーション
	if (m_parent.lock()->IsGround())
	{
		// 重力を有効化
		m_parent.lock()->GetRigid().SetUseGravity(true);

		m_machine.lock()->ChangeState(std::make_shared<PlayerLanding>());
		return true;
	}

	return false;
}

void PlayerAttackState::RotateTowardsEnemy()
{
	// 対象がいることが前提
	if (m_targetEnemy.expired()) return;

	// モデルの向き変える
	const Vector3 playerToEnemy = m_targetEnemy.lock()->GetPos() - m_parent.lock()->GetPos();
	m_parent.lock()->RotateVecXZ(playerToEnemy);
}
