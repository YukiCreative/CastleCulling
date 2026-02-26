#include "Player.h"

#include "MyLibrary/Model/AnimationModel.h"
#include "MyLibrary/Model/Model.h"
#include "MyLibrary/Physics/NoCollidable.h"
#include "MyLibrary/Physics/Collider/CapsuleCollider.h"
#include "MyLibrary/Physics/Rigid.h"
#include "MyLibrary/Core/Input.h"
#include "MyLibrary/Camera/Camera.h"
#include "MyLibrary/Camera/CameraController.h"
#include "MyLibrary/Geometry/Geometry.h"
#include "MyLibrary/Time/TimeScale.h"
#include "MyLibrary/CSV/CSVLoader.h"
#include "MyLibrary/Actor/ActorController.h"
#include "MyLibrary/Actor/AttackCol.h"
#include "MyLibrary/Sound/SoundManager.h"
#include "MyLibrary/PostEffect/PostEffectManager.h"
#include "MyLibrary/PostEffect/PostEffectVignette.h"
#include "MyLibrary/Shader/ShadowMap.h"

#include "Project/Config/ConfigDataHolder.h"
#include "Project/Enemy/Enemy.h"
#include "Project/Enemy/GroundZako/GroundZakoAttackCol.h"

#include "PlayerIdle.h"
#include "PlayerSword.h"
#include "PlayerSpecialAttackCol.h"
#include "PlayerDodgeCol.h"
#include "PlayerDamage.h"
#include "PlayerDeath.h"
#include "PlayerSpecialPoint.h"
#include "PlayerSpecialAttack.h"
#include "PlayerHardDamage.h"

#include <DxLib.h>

// DEBUG
#include "MyLibrary/Shader/ShaderDraw.h"

namespace
{
	const std::string kModelName = "Player";
	constexpr float kAnimSpeed = 30.0f;

	const Vector3 kCapsuleStartPosOffset = { 0.0f, 60.0f, 0.0f };
	const Vector3 kCapsuleEndPosOffset = {0.0f, 180.0f, 0.0f};
	const Vector3 kDodgeColOffset = { 0.0f, 120.0f, 0.0f };
	constexpr int kWeight      = 10;
	constexpr bool  kIsThrough = false;
	constexpr bool  kIsStatic  = false;
	constexpr float kRadius    = 60.0f;

	const Vector2 kDefaultDrag = {0.15f, 0.01f};
	constexpr float kMoveThreshold = 0.01f;
	constexpr float kRunThreshold = 0.4f;

	const Vector3 kTargetPosOffset = {0.0f, 200.0f, 0.0f};

	const Vector3 kLockOnOffset = {0.0f, 100.0f, 0.0f};

	constexpr float kRotSpeed = 0.5f;
	// 回転しない時に無理やり回す補正値
	constexpr float kForcedRotation = 0.5f;

	const std::string kSwordRigName = "mixamorig:RightWeaponRig";

	// 落下していると判定するまでのTick
	constexpr float kFallThreshold = 10.0f;

	// 攻撃用データ定数
	const std::string kFieldLoadPath = "Data/Save/AttackParam.csv";
	// ヘッダが長いな
	const std::string kFileHeader = "Name,Start,Duration,Damage,Interval,EffectDuration,HitStopFrame,KnockbackY,KnockbackZ,MoveY,MoveZ,MoveStart,MoveDuration,Stun,TypeAhead,ComboFrame,OtherFrame,MoveFrame,ComboID,AnimKind,IsHoming";

	// 攻撃の対象にできる範囲
	// 二乗した値です
	constexpr float kTargetableThreshold = 1000000.0f;
	// 倒れこむ攻撃に判定するノックバックの強さ
	constexpr float kHardDamageKnockbackPower = 500.0f;

	constexpr float kMaxHP = 200.0f;
	constexpr float kCrisisHitPointRatio = 0.2f;

	// ロックオン時のカメラ距離
	constexpr float kLockOnCameraDistance = 800.0f;
	const Vector3 kLockOnCameraOffset = { 150.0f, 150.0f, 0.0f };

	// その名の通り　ロックオンのイージングの速度
	constexpr float kLockOnEasingSpeed = 0.15f;

	const std::string kDamageSound = "PlayerDamage.mp3";

	// ビネット
	const Vector3 kVignetteColor = {255.0f, 0.0f, 0.0f};
	constexpr float kVignetteSpeed = 0.05f;
	constexpr float kVignetteMaxSize = 0.3f;
}

Player::Player() :
	Actor(false)
{
}

void Player::Init(std::shared_ptr<ActorController> actors)
{
	// イベントシーン用のタグを付ける
	m_name = "Player";

	m_hitPoint.Init(kMaxHP);

	m_kind = ActorKind::kPlayer;

	// プレイヤー内臓カメラ
	m_camera = std::make_shared<Camera>();
	m_camera->Init();
	// カメラの向きを初期化
	m_camera->SetTargetDir(Vector3{ 0.0f, 3.0f, -5.0f }.GetNormalize());
	CameraController::GetInstance().ChangeCamera(m_camera);

	m_model = std::make_shared<AnimationModel>();
	m_model->Init(kModelName, kAnimSpeed);

	// プレイヤーの向き変える
	m_model->RotateUpVecY(Geometry::kPi);

	auto sword = std::make_shared<PlayerSword>();
	sword->Init(weak_from_this());
	// weak_ptrとして持っておく
	m_sword = sword;
	// ActorControllerに渡す
	SpawnActor(sword);

	auto col = std::make_shared<CapsuleCollider>();
	col->Init(m_pos + kCapsuleStartPosOffset, m_pos + kCapsuleEndPosOffset, kWeight, kIsThrough, kIsStatic, kRadius);

	auto rigid = std::make_shared<Rigid>();
	rigid->Init(kDefaultDrag);

	m_collidable = std::make_shared<Collidable>();
	m_collidable->Init(col, rigid);

	m_state = std::make_shared<StateMachine<Player>>();
	m_state->Init(weak_from_this(), std::make_shared<PlayerIdle>());

	// 攻撃データを読み込んで保持
	LoadAttackDatas();

	m_actors = actors;

	// 回避判定用のでかい当たり判定
	auto dodgeCol = std::make_shared<PlayerDodgeCol>();
	dodgeCol->Init();
	SpawnActor(dodgeCol);
	m_dodgeCol = dodgeCol;

	// 必殺技ゲージ
	m_specialPoint = std::make_shared<PlayerSpecialPoint>();

	// ピンチのエフェクトを常に持っておく
	m_crisisVignette = std::make_shared<PostEffectVignette>();
	m_crisisVignette->Init();
	m_crisisVignette->SetColor(kVignetteColor);
	PostEffectManager::GetInstance().AddPostEffect(m_crisisVignette);
}

void Player::Update()
{
	m_model->Update();

	CameraRotate();

	// 状態	
	m_state->Update();
	// 回避判定の攻撃接触をリセット
	m_dodgeCol.lock()->ResetHitFlag();

	// カメラの注視点：非ロックオン時
	m_camera->SetTargetPos(m_pos + kTargetPosOffset);

	// ロックオン関連の処理
	LockOnUpdate();

	// 無敵時間を減衰
	m_invincibleTick -= 1.0f;

	// 落下判定
	FallJudgement();

	// 必殺技
	TransitionSpecialAttack();

	// ビネット
	UpdateVignette();

	// カメラ当たり判定
	m_actors->CameraCollision(m_camera);

	// 影の位置更新
	ShadowMap::GetInstance().SetShadowMapAreaPos(m_pos);

#if _DEBUG
	// デバッグコマンド
	DebugUpdate();
#endif

	// 前フレームの敵と衝突した判定をリセット
	m_isCollideEnemy = false;

	// 地面についているなら、空中回避&ジャンプを再び可能に
	if (IsGround())
	{
		ResetAirDodge();
		ResetAirJump();
	}

	// 奈落に落ちたら、Yだけ0にする
	if (m_pos.y < -5.0f)
	{
		m_pos.y = 0.0f;
	}
}

void Player::Draw() const
{
	//ShaderDraw::DrawModel(m_model, ps, vs);
	m_model->Draw();
}

void Player::CommitMove()
{
	// 速度減衰
	m_pos += m_collidable->UpdateRigid();
	// モデル、コライダーの位置を設定
	m_model->SetPos(m_pos);
	static_cast<CapsuleCollider&>(m_collidable->GetCol()).SetPos(m_pos + kCapsuleStartPosOffset, m_pos + kCapsuleEndPosOffset);
	// 回避判定を自分の位置に設定
	if (!m_dodgeCol.expired())
	{
		m_dodgeCol.lock()->SetPos(m_pos + kDodgeColOffset);
	}
}

Vector3 Player::GetLockOnOffset()
{
	return kLockOnOffset;
}

void Player::OnCollisionEnter(std::shared_ptr<Actor> actor)
{
	// 敵に触れたら
	if (actor->GetKind() == ActorKind::kEnemy)
	{
		// 敵接触フラグを立てる
		m_isCollideEnemy = true;
	}

	// ダメージ処理は敵の攻撃側にある
}

void Player::ChangeAnimation(const std::string& animName, const bool isLoop)
{
	m_model->ChangeAnimation(animName, isLoop);
}

void Player::RotateModelXZ(const Vector3& dir)
{
	RotateVecXZ(dir);
}

bool Player::CheckAnimation(const std::string& animName) const
{
	return m_model->CheckAnimName(animName);
}

const bool Player::IsMove() const
{
	return IsOperable() && Input::GetInstance().GetLeftInputAxis().SqrMagnitude() > kMoveThreshold && m_canMove;
}

const bool Player::IsRun() const
{
	return IsOperable() && Input::GetInstance().GetLeftInputAxis().SqrMagnitude() > kRunThreshold && m_canMove;
}

const bool Player::IsAnimEnd() const
{
	return m_model->IsEnd();
}

void Player::Move(const float moveSpeed)
{
	// 入力の向きをカメラの向きに補正して移動
	Vector3 inputDir = { Input::GetInstance().GetLeftInputAxis().x, 0.0f, -Input::GetInstance().GetLeftInputAxis().y };
	Vector3 vel = m_camera->RotateVecToCameraDirXZ(inputDir, Vector3::Foward());

	// 自分の真下の地面の傾きを移動に考慮
	if (IsGround())
	{
		auto mat = MGetRotVec2(Vector3::Up(), m_collidable->GetCol().GroundNormal());
		vel = VTransformSR(vel, mat);
	}

	// タイムスケールを掛ける
	m_collidable->AddVel(vel * moveSpeed * TimeScale::GetInstance().GetTimeScale());

	// 移動の向きに回転
	const Vector3 dirXZN = m_model->GetDirection().XZ().GetNormalize();
	const Vector3 velXZN = vel.XZ().GetNormalize();
	float rot = dirXZN.Cross(velXZN).y;
	float dot = dirXZN.Dot(velXZN);
	// 移動とモデルが真反対のとき
	if (rot < Geometry::kEpsilon && dot < -1.0f + Geometry::kEpsilon)
	{
		// 外積で回転してくれないので、自分で回す
		rot = kForcedRotation;
	}

	RotateY(rot * kRotSpeed * TimeScale::GetInstance().GetTimeScale());
}

void Player::AddVel(const Vector3& vel)
{
	m_collidable->AddVel(vel);
}

void Player::SetVel(const Vector3& vel)
{
	m_collidable->SetVel(vel);
}

MATRIX Player::GetMatrix() const
{
	return m_model->GetMatrix();
}

const Vector3 Player::GetDirXZ() const
{
	return m_model->GetDirection().XZ();
}

void Player::EnableSwordCol(const SwordParam& param)
{
	if (m_sword.expired()) return;
	m_sword.lock()->EnableCol(param);
}

void Player::DisableSwordCol()
{
	if (m_sword.expired()) return;
	m_sword.lock()->DisableCol();
}

DxLib::MATRIX Player::GetSwordRigMatrix()
{
	return MMult(MGetTranslate({ 0.0f, 0.0f, 0.0f }), m_model->GetFrameMatrix(kSwordRigName));
}

Vector3 Player::GetSwordRigDir()
{
	auto mat = m_model->GetFrameMatrix(kSwordRigName);

	return
	{
		mat.m[1][0],
		mat.m[1][1],
		mat.m[1][2]
	};
}

void Player::GenerateSpecialAttackCol(const SpecialAttackParam& param)
{
	auto atk = std::make_shared<PlayerSpecialAttackCol>();
	atk->Init(param, m_pos);

	SpawnActor(atk);
}

const bool Player::IsLockOn() const
{
	return !m_lockOnActor.expired();
}

std::vector<std::shared_ptr<Enemy>> Player::SerchTargetableEnemys()
{
	// 距離が一定以内のActorをActorControllerから抜き取って返す
	auto actors = m_actors->SearchActor([&](std::shared_ptr<Actor> actor) 
		{
			float dist = (m_pos - actor->GetPos()).SqrMagnitude();
			bool isWithinRange = dist < kTargetableThreshold;
			std::shared_ptr<Enemy> enemy = std::dynamic_pointer_cast<Enemy>(actor);
			return enemy && actor->CanLockOn() && isWithinRange;
		});

	std::vector<std::shared_ptr<Enemy>> enemys;

	for (auto& actor : actors)
	{
		enemys.emplace_back(std::static_pointer_cast<Enemy>(actor));
	}

	return enemys;
}

bool Player::IsFall() const
{
	return m_isGroundTick >= kFallThreshold;
}

void Player::SetAirDrag(const float dragY)
{
	auto& rigid = m_collidable->GetRigid();
	rigid.SetDrag({rigid.GetDrag().x, dragY});
}

void Player::SetAirDragDefault()
{
	m_collidable->GetRigid().SetDragDefault();
}

const CSVBaseData& Player::GetAttackBaseData() const
{
	return m_attackBaseData;
}

void Player::RotateY(const float rad)
{
	m_model->RotateUpVecY(rad);
}

void Player::RotateVecXZ(const Vector3& vec)
{
	// 入力方向にプレイヤーの向きを変える
	const Vector3 correctedDir = vec.XZ();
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

void Player::LoadAttackDatas()
{
	// 攻撃データの読み込み
	CSVLoader loader;
	m_attackBaseData = loader.LoadCSV(kFieldLoadPath, kFileHeader);
}

void Player::EndInvincible()
{
	m_invincibleTick = 0.0f;
}

bool Player::IsInvincible() const
{
	return m_invincibleTick > 0.0f;
}

bool Player::IsHitEnemyAttack() const
{
	if (m_dodgeCol.expired()) return false;

	return m_dodgeCol.lock()->IsHitEnemy();
}

void Player::CameraRotate()
{
	Vector2 rotateAxis = Input::GetInstance().GetRightInputAxis();
	// 回転方向の設定を反映
	if (ConfigDataHolder::GetInstance().IsCameraReverseH()) rotateAxis.x *= -1.0f;
	if (ConfigDataHolder::GetInstance().IsCameraReverseV()) rotateAxis.y *= -1.0f;

	m_camera->RotateCameraH(rotateAxis.x);
	m_camera->RotateCameraV(rotateAxis.y);
}

void Player::OnDamage(std::shared_ptr<AttackCol> attack)
{
	// 死んでたらスキップ
 	if (m_hitPoint.IsDead()) return;

	// 無敵状態ならスキップ
	if (IsInvincible()) return;

	// HP減らす
	m_hitPoint -= attack->GetAttackPower();

	// 音鳴らす
	SoundManager::GetInstance().Play(kDamageSound);

	// 一定割合以下になったら
	if (m_hitPoint.GetRatio() < kCrisisHitPointRatio)
	{
		// ビネットを表示
		m_isCrisis = true;
	}

	// 0になったら死亡
	if (m_hitPoint.IsDead())
	{
		m_state->ChangeState(std::make_shared<PlayerDeath>());
		return;
	}
	else
	{
		const bool isHardDamage = attack->GetKnockbackPower().SqrMagnitude() > kHardDamageKnockbackPower;
		const bool isAir = !IsGround();

		// ノックバックが一定以上の強さor空中でダメージを受けたら倒れるアニメーション
		if (isHardDamage || isAir)
		{
			m_state->ChangeState(std::make_shared<PlayerHardDamage>());
			return;
		}

		m_state->ChangeState(std::make_shared<PlayerDamage>());
		return;
	}
}

bool Player::IsTrigger(const std::string& key) const
{
	return IsOperable() && Input::GetInstance().IsTrigger(key);
}

bool Player::IsReleased(const std::string& key) const
{
	return IsOperable() && Input::GetInstance().IsReleased(key);
}

void Player::SetLockOnActor(const std::weak_ptr<Actor> actor)
{
	m_lockOnActor = actor;
}

void Player::DeleteVignette()
{
	PostEffectManager::GetInstance().RemoveEffect(m_crisisVignette);
	m_crisisVignette.reset();
}

const float& Player::GetColRadius() const
{
	return kRadius;
}

void Player::LockOnUpdate()
{
	// ロックオンを解除した瞬間
	if (m_lockOnActor.expired() && m_isBeforeLockOn)
	{
		// 手動なら
		if (m_isSelfInterruptedLockOn)
		{
			// カメラの距離を元に戻して終わり
			m_camera->SetCameraDistanceDefault();
			m_isSelfInterruptedLockOn = false;
		}
		else // 勝手に戻った→敵が死んだとき
		{
			// 次の対象を自動でロックオン
			LockOn();
		}
	}

	// 今ロックオンしてるかを記憶
	m_isBeforeLockOn = !m_lockOnActor.expired();

	// ロックオンボタンを押したとき
	if (Input::GetInstance().IsTrigger("LockOn"))
	{
		// 敵をロックオン
		// すでにロックオンしてたら解除
		if (m_lockOnActor.expired())
		{
			LockOn();
		}
		else
		{
			// 解除処理
			m_lockOnActor.reset();
			m_camera->SetCameraDistanceDefault();
			m_isSelfInterruptedLockOn = true;
		}
	}

	// こっからロックオンのカメラの処理
	if (!IsLockOn()) return;

	// 今のカメラをロックオン位置に固定
	LockOnCameraSetParam(m_camera);

	if (!m_beforeCamera.expired())
	{
		m_beforeCamera.lock()->CopyParam(m_camera);
	}

	// ロックオン中、右スティックでロックオン対象の変更ができる
	if (Input::GetInstance().GetRightInputAxis().SqrMagnitude() >= 1.0f && Input::GetInstance().GetBeforeRightInputAxis().SqrMagnitude() < 1.0f)
	{
		// 一回元のロックオン対象を覚えておく
		std::shared_ptr<Actor> beforeLockOnEnemy = m_lockOnActor.lock();

		// ロックオン可能な対象を取得
		auto canLockOnActors = m_actors->SearchActor([&](std::shared_ptr<Actor> actor)
			{
				// ロックオンできて、
				bool canLockOn = actor->CanLockOn();
				// 画面内にいるやつ(z値が負の時はカメラの裏にいるということ)
				Vector3 screenPos = ConvWorldPosToScreenPos(actor->GetPos());
				bool isInScreen = screenPos.x > 0.0f && screenPos.x < Game::kScreenWidth && 
					screenPos.y > 0.0f && screenPos.y < Game::kScreenHeight &&
					screenPos.z > 0.0f;

				return canLockOn && isInScreen;
			});

		// それぞれの敵の位置を画面の位置に変換
		// ロックオン対象のスクリーン位置を上下左右に増やした要素数
		std::vector<std::pair<float, std::shared_ptr<Actor>>> screenPosMap;

		for (auto& actor : canLockOnActors)
		{
			// 最初に取得したときの変数を持ってこれたら綺麗なのだが…
			Vector3 screenPos = ConvWorldPosToScreenPos(actor->GetPos());
			screenPosMap.emplace_back(screenPos.x, actor);
			screenPosMap.emplace_back(screenPos.x + Game::kScreenWidth, actor);
			screenPosMap.emplace_back(screenPos.x - Game::kScreenWidth, actor);
		}

		float lockOnActorScreenPosX = ConvWorldPosToScreenPos(m_lockOnActor.lock()->GetPos()).x;

		float resultDist = FLT_MAX;

		// 入力の方向で、かつ距離が近いやつを採用
		for (auto& actorPos : screenPosMap)
		{
			float dist = actorPos.first - lockOnActorScreenPosX;
			if (Input::GetInstance().GetRightInputAxis().x >= 0.0f)
			{
				// 右方向
				if (dist <= 0.0f) continue;
				if (dist < resultDist)
				{
					resultDist = dist;
					m_lockOnActor = actorPos.second;
				}
			}
			else
			{
				if (dist >= 0.0f) continue;
				if (fabsf(dist) < fabsf(resultDist))
				{
					resultDist = dist;
					m_lockOnActor = actorPos.second;
				}
			}
		}

		// もしさっきまでロックオンしてたやつと同じやつなら(ゲーム上にロックオンできる敵が1体しかいない時とか)
		// 何もしない
		if (m_lockOnActor.lock() == beforeLockOnEnemy) return;

		// イージング開始
		StartEasingToLockOnEnemy();
	}
}

void Player::LockOn()
{
	// ロックオン処理

	// プレイヤーに一番近いロックオン可能な対象を取得
	auto canLockOnActors = m_actors->SearchActor([&](std::shared_ptr<Actor> actor) {return actor->CanLockOn(); });
	float minDist = FLT_MAX;
	for (auto& enemy : canLockOnActors)
	{
		float playerToEnemy = (enemy->GetPos() - m_pos).SqrMagnitude();
		if (playerToEnemy < minDist)
		{
			m_lockOnActor = enemy;
			minDist = playerToEnemy;
		}
	}

	// ロックオン出来たら
	if (!m_lockOnActor.expired())
	{
		// イージング開始
		StartEasingToLockOnEnemy();
	}
	else
	{
		// でなければカメラをリセットする
		m_camera->SetCameraDistanceDefault();
	}
}

void Player::LockOnCameraSetParam(std::shared_ptr<Camera> camera)
{
	// それぞれの位置の中間を注視する
	Vector3 targetPos = (m_lockOnActor.lock()->GetPos() + m_lockOnActor.lock()->GetLockOnOffset() + m_pos + GetLockOnOffset()) * 0.5f;
	camera->SetTargetPos(targetPos);
	// enemy->playerの向きを設定
	Vector3 enemyToPlayer = m_pos - m_lockOnActor.lock()->GetPos();
	Vector3 enemyToPlayerN = enemyToPlayer.GetNormalize();
	// プレイヤーの肩越しにカメラが来るように補正
	// Y軸回転
	MATRIX offsetRotateMatH = MGetRotVec2(Vector3::Foward(), enemyToPlayer.XZ());
	Vector3 targetOffset = VTransformSR(kLockOnCameraOffset, offsetRotateMatH);
	Vector3 tempCameraPos = m_pos;
	tempCameraPos.y = targetPos.y;
	Vector3 targetDir = ((tempCameraPos + targetOffset) - targetPos).GetNormalize();
#if _DEBUG
	DrawSphere3D(tempCameraPos, 10, 10, 0xff0000, 0xffffff, true);
	DrawSphere3D(targetPos, 10, 10, 0xff0000, 0xffffff, true);
	DrawLine3D(targetPos, targetPos + targetDir * 100.0f, 0xff0000);
#endif
	camera->SetTargetDir(targetDir);
	// プレイヤーとロックオン対象がどちらもカメラに収まるようにする
	camera->SetTargetDistance(enemyToPlayer.Magnitude() + 300.0f);
}

void Player::StartEasingToLockOnEnemy()
{
	// 新しいカメラを作成
	auto easeTarget = std::make_shared<Camera>(*m_camera);
	// ロックオンの位置にカメラを置く
	LockOnCameraSetParam(easeTarget);
	m_beforeCamera = easeTarget;
	// イージングを開始
	CameraController::GetInstance().EasingCamera(easeTarget, kLockOnEasingSpeed);
	// 今イージングしているカメラの参照に乗り換え
	m_camera = CameraController::GetInstance().GetCurrentCamera();
}

void Player::StopVel()
{
	m_collidable->GetRigid().Stop();
}

Vector3 Player::GetVel() const
{
	return m_collidable->GetVel();
}

float Player::GetHPRatio() const
{
	return m_hitPoint.GetRatio();
}

float Player::GetSPRatio() const
{
	return m_specialPoint->GetRatio();
}

void Player::AddSpecialPoint(const float amount)
{
	m_specialPoint->AddSP(amount);
}

void Player::TransitionSpecialAttack()
{
	// SPが満タンで必殺技ボタンが押されたら
	// 状態遷移
	const bool isInput = Input::GetInstance().IsTrigger("SpecialAttack");
	if (isInput && m_specialPoint->IsMax())
	{
		m_state->ChangeState(std::make_shared<PlayerSpecialAttack>());
		// 必殺技ゲージをゼロに
		m_specialPoint->Clear();
		return;
	}
}

bool Player::IsSkillAttack() const
{
	// 操作可能かも考慮する
	return IsOperable() && Input::GetInstance().IsTrigger("SkillAttack");
}

void Player::FallJudgement()
{
	if (!IsGround())
	{
		m_isGroundTick += TimeScale::GetInstance().GetTimeScale();
	}
	else
	{
		m_isGroundTick = 0.0f;
	}
}

void Player::DebugUpdate()
{
	// 原点に戻る
	if (CheckHitKey(KEY_INPUT_H))
	{
		m_pos = { 0.0f, 500.0f, 0.0f };
		m_collidable->GetRigid().Stop();
	}

	// 攻撃データを再読み込み
	if (Input::GetInstance().IsTrigger("ReloadPlayerAttackData"))
	{
		printf("プレイヤーの攻撃データを再読み込みしました\n");
		LoadAttackDatas();
	}

	// プレイヤー必殺技MAX
	if (CheckHitKey(KEY_INPUT_M))
	{
		m_specialPoint->AddSP(1.0f);
	}

	// プレイヤー全回復
	if (CheckHitKey(KEY_INPUT_1))
	{
		m_hitPoint.Refresh();
	}
}

void Player::UpdateVignette()
{
	// インスタンスないことないと思うけど一応
	if (!m_crisisVignette) return;

	// もしHP割合がピンチなら
	if (m_isCrisis)
	{
		m_vignetteTimer += TimeScale::GetInstance().GetTimeScale();

		// サイズを変えてアニメーションしながら表示
		m_crisisVignette->SetSize(fabsf(sinf(m_vignetteTimer * kVignetteSpeed) * kVignetteMaxSize));
	}
	else
	{
		m_vignetteTimer = 0.0f;
		m_crisisVignette->SetSize(0.0f);
	}
}
