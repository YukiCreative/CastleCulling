#pragma once
#include "MyLibrary/Actor/Actor.h"
#include "MyLibrary/Utility/StateMachine.h"
#include "MyLibrary/Geometry/Quaternion.h"
#include "MyLibrary/Utility/RangeLimitedValue.h"
#include "MyLibrary/CSV/CSVBaseData.h"

#include "Project/Other/HitPoint.h"

#include <string>

class AnimationModel;
class Camera;
class PlayerSword;
class ActorController;
class PlayerDodgeCol;
class AttackCol;
class Enemy;
struct SwordParam;
struct SpecialAttackParam;
class PlayerSpecialPoint;
class PostEffectVignette;

namespace DxLib
{
	struct tagMATRIX;
}

class Player : public Actor, public std::enable_shared_from_this<Player>
{
public:
	Player();

	void Init(std::shared_ptr<ActorController> actors);
	void Update() override;
	void Draw() const override;

	void CommitMove() override;

	Vector3 GetLockOnOffset() override;

	void OnCollisionEnter(std::shared_ptr<Actor> actor) override;

	// アニメーション変更
	void ChangeAnimation(const std::string& animName, const bool isLoop) override;
	// 回転
	void RotateModelXZ(const Vector3& dir) override;
	// アニメーションチェック
	bool CheckAnimation(const std::string& animName) const;
	// プレイヤーの移動の遷移に使う
	// 入力があり、移動できる状態か
	const bool IsMove() const;
	const bool IsRun() const;
	// アニメーションが終了したか(ループするアニメーションには無効)
	const bool IsAnimEnd() const;
	// 移動の処理　移動の向きに回転もする
	// 複数の状態で汎用的に使うためここに置いておく
	void Move(const float moveSpeed);
	// Rigidの仲介
	void AddVel(const Vector3& vel);
	void SetVel(const Vector3& vel);
	// モデルの行列を返します
	DxLib::tagMATRIX GetMatrix() const;

	// XZ平面での向き
	const Vector3 GetDirXZ() const;

	// 剣
	
	// 剣の当たり判定を有効化
	void EnableSwordCol(const SwordParam& param);
	// 剣の当たり判定を無効化
	void DisableSwordCol();
	// 剣のあるべき位置を返します
	DxLib::tagMATRIX GetSwordRigMatrix();
	// 剣の向き
	Vector3 GetSwordRigDir();

	// ロックオン関係

	// ロックオンしてるか
	const bool IsLockOn() const;
	// ロックオンしてる対象を取得
	std::weak_ptr<Actor> GetLockOnActor() const { return m_lockOnActor; }

	// 周囲のターゲット可能な存在を返す
	// 攻撃ステートが使う
	std::vector<std::shared_ptr<Enemy>> SerchTargetableEnemys();

	// 空中制御

	// 地面についてない状態が数フレーム続いたらtrueになる
	// これで判定することで状態が頻繁に切り替わることを抑制できる
	bool IsFall() const;
	// 空中の抵抗を変えます
	void SetAirDrag(const float dragY);
	// 空中の抵抗をデフォルトに戻します
	void SetAirDragDefault();

	// 攻撃ステート用データ
	const CSVBaseData& GetAttackBaseData() const;

	std::weak_ptr<Camera> GetCamera() const { return m_camera; }

	// モデル回転
	void RotateY(const float rad);
	// 引数のXZ成分を見てその向きにモデルを向かせます
	void RotateVecXZ(const Vector3& vec);

	void LoadAttackDatas();

	// 無敵とか回避とか

	// 無敵時間を付与
	// 指定された時間よりすでに長い無敵時間を持っているときはそっち優先
	void SetInvincibleTick(const float invincibleTick) { m_invincibleTick = std::max(invincibleTick, m_invincibleTick); }
	// 無敵判定を終了
	void EndInvincible();
	// 無敵かどうか
	bool IsInvincible() const;
	// 回避判定が敵の攻撃に当たった
	bool IsHitEnemyAttack() const;

	// 速度による移動を止める
	void StopVel(); 
	// 普通に移動速度を返すだけ
	Vector3 GetVel() const;

	// 現在のHPの、最大HPに対する割合
	float GetHPRatio() const;
	float GetSPRatio() const;

	// 必殺技

	// 必殺技当たり判定出現
	void GenerateSpecialAttackCol(const SpecialAttackParam& param);
	// 必殺技ゲージを増加させる
	void AddSpecialPoint(const float amount);
	// 必殺技遷移処理
	// 各状態から実行
	void TransitionSpecialAttack();

	// 敵と当たったか
	bool IsCollideEnemy() const { return m_isCollideEnemy; }

	// 長押し攻撃の条件をまとめただけ
	bool IsSkillAttack() const;

	// ダメージを受ける
	void OnDamage(std::shared_ptr<AttackCol> attack);

	// 入力関係

	// プレイヤーを操作できなくするかどうか
	void SetIsOperable(const bool operable) { m_isOperable = operable; }
	bool IsOperable() const { return m_isOperable; }

	// プレイヤーが操作できるかを考慮したInput関数のラップ関数
	bool IsTrigger(const std::string& key) const;
	bool IsReleased(const std::string& key) const;

	// 空中で回避可能か返す
	bool CanAirDodge() const { return !m_isAirDodged; }
	// 空中回避しました
	void AirDodged() { m_isAirDodged = true; }
	// 空中回避復活
	void ResetAirDodge() { m_isAirDodged = false; }
	// 空中でジャンプ可能か返す
	bool CanAirJump() const { return !m_isAirJump; }
	// 空中ジャンプしました
	void AirJumped() { m_isAirJump = true; }
	// 空中ジャンプ復活
	void ResetAirJump() { m_isAirJump = false; }

	std::weak_ptr<PlayerSword> GetSword() { return m_sword; }

	// 外部からロックオンを操作する
	void SetLockOnActor(const std::weak_ptr<Actor> actor);

	// ビネットを削除
	void DeleteVignette();

	// 当たり判定の幅返す
	const float& GetColRadius() const;

private:

	std::shared_ptr<AnimationModel> m_model;
	std::shared_ptr<StateMachine<Player>> m_state;
	std::weak_ptr<PlayerDodgeCol> m_dodgeCol;
	std::weak_ptr<PlayerSword> m_sword;
	std::shared_ptr<Camera> m_camera;
	std::weak_ptr<Camera> m_beforeCamera;
	std::weak_ptr<Actor> m_lockOnActor;
	std::shared_ptr<ActorController> m_actors;
	std::shared_ptr<PostEffectVignette> m_crisisVignette;
	bool m_isCrisis = false;
	float m_vignetteTimer = 0.0f;
	CSVBaseData m_attackBaseData;
	bool m_canMove = true;
	bool m_isCollideEnemy = false;
	// ロックオンしていいか
	bool m_canLockOn = true;
	// 手動でロックオンをやめた瞬間かどうか
	bool m_isSelfInterruptedLockOn = false;
	// 1フレーム前にロックオンしていたかどうか
	// ロックオンをやめた瞬間を判定したい
	bool m_isBeforeLockOn = false;
	// 空中ですでに回避したかどうか
	bool m_isAirDodged = false;
	// 空中でジャンプしたかどうか
	bool m_isAirJump = false;
	// そもそも操作できるかどうか
	bool m_isOperable = true;
	// 体力
	HitPoint m_hitPoint;
	// 必殺技ゲージ
	std::shared_ptr<PlayerSpecialPoint> m_specialPoint;

	// 連続して地面についているTickを測る
	// IsGroundの不安定さを吸収するための処理に使っている
	// その他の判定にはあんまり使えないかも
	float m_isGroundTick = 0.0f;

	// あとどれくらい無敵なのかを表している
	// 0以下なら無敵でない
	float  m_invincibleTick = 0.0f;

private:

	// プレイヤーの入力でカメラを回す
	void CameraRotate();

	// ロックオンしているときのカメラ処理とか
	void LockOnUpdate();

	// 対象を探してロックオンする
	void LockOn();

	void LockOnCameraSetParam(std::shared_ptr<Camera> camera);

	// ロックオンしている敵にカメラを向けるイージング
	void StartEasingToLockOnEnemy();

	// 落下判定
	void FallJudgement();

	// 特定のキーを押したら何か起こるみたいなデバッグ処理
	void DebugUpdate();

	// ポストエフェクト
	void UpdateVignette();
};