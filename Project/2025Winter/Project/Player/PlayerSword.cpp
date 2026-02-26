#include "PlayerSword.h"

#include "MyLibrary/Physics/Collider/CapsuleCollider.h"
#include "MyLibrary/Physics/Collidable.h"
#include "MyLibrary/Physics/Rigid.h"
#include "MyLibrary/Model/Model.h"
#include "MyLibrary/Time/TimeScale.h"
#include "MyLibrary/Effect/EffectManager.h"
#include "MyLibrary/Effect/EffekseerEffect.h"
#include "MyLibrary/Geometry/Geometry.h"
#include "MyLibrary/Sound/SoundManager.h"

#include "Project/Player/Player.h"
#include "Project/Enemy/Enemy.h"
#include "Project/Config/ConfigDataHolder.h"

#include "PlayerAttackColHitActor.h"

#include <DxLib.h>

namespace
{
	const Vector3 kColEndOffset = {0.0f, 200.0f, 0.0f};
	const Vector3 kBigColEndOffset = { 0.0f, 800.0f, 0.0f };
	const MATRIX kPosOffsetMat = MGetTranslate({0.0f, -20.0f, 0.0f});
	constexpr float kColRadius = 50.0f;
	constexpr float kBigColRadius = 300.0f;

	const std::string kModelName = "greatsword";

	const std::string kEffectName = "SwordTrajectory.efkefc";
	const std::string kBoldEffectName = "SwordTrajectory_Bold.efkefc";

	const std::string kSwingSound = "SwordSwing.mp3";
	const std::string kHitSound = "SwordHit.mp3";
	const std::string kHardHitSound = "SwordHardHit.mp3";

	// とりあえず固定値でヒットストップ
	constexpr float kHitStopTimeScale = 0.1f;

	// エフェクトのオフセット
	constexpr float kEffectOffset = 100.0f;
}

PlayerSword::PlayerSword() :
	m_isEnable(false)
{
	m_kind = ActorKind::kPlayerAttack;
}

PlayerSword::~PlayerSword()
{
}

void PlayerSword::Init(std::weak_ptr<Player> player)
{
	m_player = player;

	auto col = std::make_shared<CapsuleCollider>();
	col->Init(m_pos, m_pos + kColEndOffset, 0, true, true, kColRadius);

	auto rigid = std::make_shared<Rigid>();
	rigid->Init({0.0f, 0.0f});

	m_collidable = std::make_shared<Collidable>();
	m_collidable->Init(col, rigid);

	m_model = std::make_shared<Model>();
	m_model->Init(kModelName);
}

void PlayerSword::Update()
{
	if (m_hitStopTimer == 0)
	{
		TimeScale::GetInstance().SetTimeScale(1.0f);
	}
	--m_hitStopTimer;

	// 当たった敵の再判定カウントを進める
	std::list<std::shared_ptr<HitActor>> rest;
	for (auto& hit : m_hitActors)
	{
		hit->tick -= TimeScale::GetInstance().GetTimeScale();

		// 一定時間が経過したActorは再びこの攻撃判定を食らうようになる
		if (hit->tick < 0.0f) continue;

		// 残ったやつ
		rest.emplace_back(hit);
	}
	// 更新
	m_hitActors = rest;

	if (!m_effect.expired())
	{
		// 寿命タイマー計測
		m_effectTimer += TimeScale::GetInstance().GetTimeScale();
		// 寿命を迎えたエフェクトを手動で消す
		// これはスローモーションに対応するための処置
		if (m_effectTimer > m_effectDuration)
		{
			// Killだと軌跡がすぐに消えてしまうので削除トリガーで対応
			m_effect.lock()->SendTrigger(0);
		}
	}
}

void PlayerSword::Draw() const
{
	m_model->Draw();
}

void PlayerSword::CommitMove()
{
	if (m_player.expired()) return;

	// 剣の位置と回転を、モデルと当たり判定に反映(補正もつける)
	auto mat = MMult(kPosOffsetMat, m_player.lock()->GetSwordRigMatrix());

	m_model->SetMatrix(mat);
	m_pos = { mat.m[3][0],mat.m[3][1] ,mat.m[3][2] };

	// 剣の当たり判定を決定
	auto& capsule = static_cast<CapsuleCollider&>(m_collidable->GetCol());
	if (m_isBigSword)
	{
		capsule.SetPos(m_pos, m_pos + VTransformSR(kBigColEndOffset, mat));
		capsule.SetRadius(kBigColRadius);
	}
	else
	{
		capsule.SetPos(m_pos, m_pos + VTransformSR(kColEndOffset, mat));
		capsule.SetRadius(kColRadius);
	}

	// エフェクトの位置を設定
	if (!m_effect.expired())
	{
		// 回転
		m_effect.lock()->SetRotate(m_player.lock()->GetSwordRigMatrix());
		m_effect.lock()->SetPos(m_pos + m_player.lock()->GetSwordRigDir() * kEffectOffset);
	}
}

void PlayerSword::OnCollisionStay(std::shared_ptr<Actor> other)
{
	// enableでなければreturn
	if (!m_isEnable) return;

	// 一定時間内に当たったことがある敵はスキップ
	for (auto& hit : m_hitActors)
	{
		if (hit->actor.expired()) continue;

		if (hit->actor.lock() == other) return;
	}

	// 敵にあたったなら
	if (other->GetKind() == ActorKind::kEnemy)
	{
		// 効果音とか

		// ダメージを与える
		std::static_pointer_cast<Enemy>(other)->OnDamage(shared_from_this());

		// 音出す
		// 強攻撃属性を持っている攻撃は音を強くする
		// とりあえず今は攻撃力で
		if (m_attackPower > 150.0f)
		{
			SoundManager::GetInstance().Play(kHardHitSound, 10000);
		}
		else
		{
			SoundManager::GetInstance().Play(kHitSound, 10000);
		}

		// ヒットストップ
		TimeScale::GetInstance().SetTimeScale(kHitStopTimeScale);
		m_hitStopTimer = m_hitStopFrame;

		// 必殺技ゲージを溜める
		m_player.lock()->AddSpecialPoint(0.1f);

		// 今ロックオンしてないなら、当たった敵にロックオン
		if (!m_player.lock()->IsLockOn() && ConfigDataHolder::GetInstance().IsAutoLockOn())
		{
			m_player.lock()->SetLockOnActor(other);
		}

		// 当たった敵を記憶
		m_hitActors.emplace_back(std::make_shared<HitActor>(m_hitInterval, other));
	}
}

void PlayerSword::EnableCol(const SwordParam& param)
{
	m_attackPower = param.attackDamage;
	m_stunPower = param.stunDamage;
	m_knockbackPower = param.knockBack;
	m_hitStopFrame = param.hitStopFrame;
	m_hitInterval = param.hitInterval;

	// もしエフェクトがまだ存在するならそれを消す
	if (!m_effect.expired())
	{
		m_effect.lock()->Kill();
	}

	// エフェクト出現
	if (m_isBigSword)
	{
		m_effect = EffectManager::GetInstance().GenerateEffect(kBoldEffectName, m_pos);
	}
	else
	{
		m_effect = EffectManager::GetInstance().GenerateEffect(kEffectName, m_pos);
	}
	m_effect.lock()->SetIsAffectedTimeScale(false);
	// 動的パラメータXがエフェクトの寿命になっているので設定
	m_effectDuration = param.effectDuration;
	// タイマーリセット
	m_effectTimer = 0.0f;
	m_isEnable = true;

	// 音再生
	SoundManager::GetInstance().Play(kSwingSound, 10000);
}

void PlayerSword::DisableCol()
{
	m_isEnable = false;
	// 攻撃の多重ヒット回避用リストをクリア
	ResetHitActorList();
}

void PlayerSword::SetBigSword(const bool bigOrNot)
{
	m_isBigSword = bigOrNot;
}

void PlayerSword::ResetHitActorList()
{
	m_hitActors.clear();
}
