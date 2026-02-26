#include "Enemy.h"
#include "MyLibrary/Model/AnimationModel.h"
#include "MyLibrary/Geometry/Geometry.h"
#include "MyLibrary/Time/TimeScale.h"
#include "MyLibrary/Actor/AttackCol.h"
#include "MyLibrary/Physics/Collidable.h"
#include "MyLibrary/Physics/Rigid.h"
#include "MyLibrary/Physics/Collider/Collider3D.h"
#include "MyLibrary/Effect/EffekseerEffect.h"
#include "MyLibrary/Effect/EffectManager.h"
#include "MyLibrary/UI/UIController.h"

#include "Project/UI/Controller/EnemyUI.h"

#include "Project/Player/Player.h"

namespace
{
	constexpr float kHoverTick = 25.0f;

	const std::string kExistEffect = "EnemyExist.efkefc";
	const std::string kDefaultDeathEffect = "EnemyDeath.efkefc";

	constexpr float kDragIncreaseSpeed = 0.001f;

	constexpr float kKnockUpDragY = 0.1f;
}

Enemy::Enemy() :
	Actor(true)
{
	// 種類
	m_kind = ActorKind::kEnemy;

	auto eff = EffectManager::GetInstance().GenerateEffect(kExistEffect, m_pos);
	DrawSphere3D(m_pos, 500, 10, 0, 0, 1);
	eff.lock()->SetScale({100.0f, 100.0f, 100.0f});
}

void Enemy::SetPlayerRef(const std::weak_ptr<Player> player)
{
	m_player = player;
}

void Enemy::SetActorControllerRef(const std::weak_ptr<ActorController> actors)
{
	m_actors = actors;
}

void Enemy::InitUI(const std::weak_ptr<UIController> ui)
{
	m_enemyUI = std::make_shared<EnemyUI>();
	m_enemyUI->Init(weak_from_this(), ui.lock());

	m_ui = ui;
}

void Enemy::OnCollisionEnter(std::shared_ptr<Actor> other)
{
	// プレイヤーと接触したらフラグを立てる
	if (other->GetKind() == ActorKind::kPlayer)
	{
		m_isCollidePlayer = true;
	}
}

void Enemy::OnDamage(std::shared_ptr<AttackCol> attack)
{
	// 死んでたらダメージを受けない
	if (m_isDead) return;

	// ダメージを受ける
	m_hitPoint -= attack->GetAttackPower();
	m_stunCharge += attack->GetStunPower();

	// 攻撃を受けたらとりあえず振動する
	StartVibrate();
	// ヒットエフェクトを再生
	EffectManager::GetInstance().GenerateEffect("HitEffect.efkefc", (m_pos + attack->GetPos()) * 0.5f);

	m_hoverTick = kHoverTick;

	// 各状態遷移
	if (m_hitPoint.IsDead())
	{
		m_isDead = true;

		// 死んでたら死亡状態へ
		ChangeStateDeath();
		return;
	}

	// 剛健フラグなら怯み状態をすべて受け付けない
	if (m_isUndaunted)
	{
		// スタンのダメージも受けない
		return;
	}
	else
	{
		m_stunPoint -= attack->GetStunPower();
	}
	
	// プレイヤーから離れる方向にノックバックを計算
	const Vector3 playerToEnemy = m_pos.XZ() - m_player.lock()->GetPos().XZ();
	const Vector3 knockback = VTransformSR(attack->GetKnockbackPower(), MGetRotVec2(Vector3::Foward(), playerToEnemy));

	// 下方向に打ち下ろされたら打ち下ろしを受けるための処理
	if (knockback.y < 0.0f)
	{
		Meteor();
	}

	// ノックバック実行
	AddVel(knockback);

	// 上方向に打ち上げられたら打ちあがり状態へ
	if (attack->GetKnockbackPower().y > Geometry::kEpsilon)
	{
		ChangeStateKnockUp();
		return;
	}

	// 死んでいなかったら
	// スタンしているかどうかで状態を分ける
	if (m_stunPoint.IsDead())
	{
		// ブレイク
		ChangeStateBreak();
		return;
	}

	// 一定量のスタンダメージを受けたら
	if (m_stunCharge > 3.0f) // <-TODO:敵の種類によって変えられるようにする
	{
		// リセット
		m_stunCharge = 0.0f;
		// ダメージ状態へ
		ChangeStateDamage();
		return;
	}
}

void Enemy::ChangeAnimation(const std::string& animName, const bool isLoop)
{
	m_model->ChangeAnimation(animName, isLoop);
}

void Enemy::RotateModelXZ(const Vector3& dir)
{
	// 入力方向にプレイヤーの向きを変える
	const Vector3 correctedDir = dir.XZ();
	const Vector3 playerDir = GetDirXZ();
	const Vector3 cross = correctedDir.Cross(playerDir);
	const float corner = Geometry::Corner(correctedDir, playerDir);
	if (cross.y < 0)
	{
		RotateY(corner);
	}
	else
	{
		RotateY(-corner);
	}
}

void Enemy::ChangeAnimNotOverwrite(const std::string& animName, const bool isLoop)
{
	if (m_model->CheckAnimName(animName)) return;
	m_model->ChangeAnimation(animName, isLoop);
}

bool Enemy::CheckAnimName(const std::string& animName) const
{
	return m_model->CheckAnimName(animName);
}

bool Enemy::IsAnimEnd() const
{
	if (!m_model) return false;

	return m_model->IsEnd();
}

void Enemy::Death()
{
	// 関数実行
	if (m_onDeadEvent)
	{
		m_onDeadEvent();
	}

	// UI消す
	m_enemyUI->Destroy();
	// エフェクト消す
	if (!m_deathEffect.expired())
	{
		m_deathEffect.lock()->Kill();
	}
	// 自分も消す
	Destroy();
}

void Enemy::AddVel(const Vector3& vel)
{
	m_collidable->AddVel(vel);
}

const Vector3 Enemy::GetDirXZ() const
{
	return m_model->GetDirection().XZ();
}

std::shared_ptr<Player> Enemy::GetPlayer() const
{
	return m_player.lock();
}

void Enemy::RotateY(const float rad)
{
	m_model->RotateUpVecY(rad);
}

void Enemy::RotateVecXZ(const Vector3& vec)
{
	// 入力方向にプレイヤーの向きを変える
	const Vector3 correctedDir = vec.XZ();
	const Vector3 playerDir = GetDirXZ();
	const Vector3 cross = correctedDir.Cross(playerDir);
	const float corner = Geometry::Corner(correctedDir, playerDir);
	// XZ平面に限っては、外積の値で正負がわかる
	if (cross.y < 0)
	{
		RotateY(corner);
	}
	else
	{
		RotateY(-corner);
	}
}

void Enemy::RotateToPlayer(const float rotSpeed)
{
	// プレイヤーのほうを向く
	const Vector3 enemyToPlayerXZN = (GetPlayer()->GetPos().XZ() - m_pos.XZ()).GetNormalize();
	const Vector3 cross = enemyToPlayerXZN.Cross(GetDirXZ());

	m_model->RotateUpVecY(cross.y * rotSpeed);
}

void Enemy::KnockbackPlayer(const Vector3& originPos, const Vector3& knockbackPower)
{
	assert(!m_player.expired() && "プレイヤーの参照がない");

	const Vector3 originToPlayerN = (m_player.lock()->GetPos().XZ() - originPos.XZ()).GetNormalize();
	auto mat = MGetRotVec2(Vector3::Foward(), originToPlayerN);
	m_player.lock()->AddVel(VTransformSR(knockbackPower, mat));
	// プレイヤーをノックバックの向きに回転
	m_player.lock()->RotateVecXZ(-originToPlayerN);
}

bool Enemy::IsBreak() const
{
	return m_stunTick > 0.0f;
}

void Enemy::UpdateEnemy()
{
	UpdateModelVibrate();
	UpdateStunTick();
	KnockUpUpdate();
	PositionCorrection();
	DeathEffectUpdate();

	m_isCollidePlayer = false;
}

void Enemy::UpdateModelVibrate()
{
	if (m_modelVibrateFrame < 0)
	{
		m_modelVibrateOffset = Vector3::Zero();
		return;
	}

	m_modelVibrateOffset = {static_cast<float>(GetRand(static_cast<int>(m_modelVibrateFrame))),
		static_cast<float>(GetRand(static_cast<int>(m_modelVibrateFrame))),
		static_cast<float>(GetRand(static_cast<int>(m_modelVibrateFrame))) };

	--m_modelVibrateFrame;
}

void Enemy::StartVibrate()
{
	m_modelVibrateFrame = 20;
}

void Enemy::UpdateStunTick()
{
	m_stunTick -= TimeScale::GetInstance().GetTimeScale();

	// 0以下にならない
	if (m_stunTick < 0.0f)
	{
		m_stunTick = 0.0f;
	}
}

void Enemy::KnockUpUpdate()
{
	m_hoverTick -= TimeScale::GetInstance().GetTimeScale();

	// 一定時間敵の重力方向の移動を制限
	if (m_hoverTick > 0.0f)
	{
		Vector3 tempVel = m_collidable->GetRigid().GetVelNoTimeScale();
		if (tempVel.y < 0.0f) tempVel.y = 0.0f;
		m_collidable->GetRigid().SetVel(tempVel);
	}

	// 撃ちあがり状態ならこの後の処理を実行する
	if (!m_isKnockUp) return;

	// だんだんY方向の抵抗を下げる
	auto& rigid = m_collidable->GetRigid();
	Vector2 newDrag = rigid.GetDrag();
	// いつもの状態に戻ったら
	if (newDrag.y < rigid.GetDefaultDrag().y)
	{
		// その時点で抵抗の減少を行わない
		rigid.SetDragDefault();
	}
	else
	{
		// そうでないなら減少
		newDrag.y -= kDragIncreaseSpeed;
		// 適用
		rigid.SetDrag(newDrag);
	}

	// 地面についたら状態終了
	if (IsGround())
	{
		m_isKnockUp = false;
		m_collidable->GetRigid().SetDragDefault();
	}
}

void Enemy::GenerateDeathEffect(const std::string& name)
{
	// すでに生成されてるならそれを消して新しいエフェクトを出す
	if (!m_deathEffect.expired())
	{
		m_deathEffect.lock()->Kill();
	}

	m_deathEffect = EffectManager::GetInstance().GenerateEffect(name, m_pos);
}

void Enemy::GenerateDeathEffect()
{
	// すでに生成されてるならそれを消して新しいエフェクトを出す
	if (!m_deathEffect.expired())
	{
		m_deathEffect.lock()->Kill();
	}

	// デフォルト
	m_deathEffect = EffectManager::GetInstance().GenerateEffect(kDefaultDeathEffect, m_pos);
}

void Enemy::PositionCorrection()
{
	// Yが0以下なら0に戻す
	// 貫通対策
	// 今の地面がY＝0なのでこれでひとまずやる
	if (m_pos.y < -10.0f)
	{
		m_pos.y = 0.0f;
	}
}

void Enemy::DeathEffectUpdate()
{
	// エフェクト追従
	if (m_deathEffect.expired()) return;

	m_deathEffect.lock()->SetPos(m_pos);
}

void Enemy::StartStun(const float stunTime)
{
	m_stunTick = stunTime;
}

float Enemy::GetHPRatio() const
{
	return m_hitPoint.GetRatio();
}

void Enemy::SetUndaunted(const bool isUndaunted)
{
	m_isUndaunted = isUndaunted;
}

void Enemy::StopVel()
{
	m_collidable->GetRigid().Stop();
}

void Enemy::SetIsGround(const bool isGroundOrNot)
{
	m_collidable->GetCol().SetIsGround(isGroundOrNot);
}

void Enemy::StartKnockUp()
{
	m_isKnockUp = true;
	// 上方向の抵抗を上げる
	m_collidable->GetRigid().SetDrag({ m_collidable->GetRigid().GetDrag().x, kKnockUpDragY });
}

void Enemy::Meteor()
{
	// 浮いている敵は浮くのをやめる
	m_hoverTick = 0.0f;
}

void Enemy::GenerateCautionEffect()
{
	m_cautionEffect = EffectManager::GetInstance().GenerateEffect("EnemyAttackCaution.efkefc", m_pos);
	m_cautionEffect.lock()->GetHandle();
}