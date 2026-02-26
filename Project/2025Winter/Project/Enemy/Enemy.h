#pragma once
#include "MyLibrary/Actor/Actor.h"

#include "Project/Other/HitPoint.h"

#include <functional>
#include <string>

class AnimationModel;
struct BattleObjectStatus;
class Player;
class AttackCol;
class ActorController;
class EffekseerEffect;
class EnemyUI;
class UIController;

// 敵の基底クラス
class Enemy abstract : public Actor, public std::enable_shared_from_this<Enemy>
{
public:
	Enemy();

	// 初期化時に呼ばれる
	// 各Enemyは気にしなくていい
	void SetPlayerRef(const std::weak_ptr<Player> player);
	void SetActorControllerRef(const std::weak_ptr<ActorController> actors);
	// UIを初期化する
	void InitUI(const std::weak_ptr<UIController> ui);
	virtual void Init(const BattleObjectStatus& status) abstract;

	virtual void OnCollisionEnter(std::shared_ptr<Actor> other) override;

	// プレイヤー側が呼ぶ
	void OnDamage(std::shared_ptr<AttackCol> attack);
	// それぞれのダメージ状態へ遷移する
	virtual void ChangeStateDamage() abstract;
	// それぞれの死亡状態へ遷移する
	virtual void ChangeStateDeath() abstract;
	// ブレイク
	virtual void ChangeStateBreak() abstract;
	// 待機状態
	virtual void ChangeStateIdle() abstract;
	// 打ちあがり状態
	virtual void ChangeStateKnockUp() abstract;

	// プレイヤーが参照する、敵の半径
	virtual float GetColRadius() abstract;
	virtual Vector3 GetHPUIPos() abstract;

	// アニメーションを変える
	void ChangeAnimation(const std::string& animName, const bool isLoop) override;
	// XZ平面で指定の向きにモデルを回転
	void RotateModelXZ(const Vector3& dir) override;
	// アニメーションが同じだったら切り替えない
	void ChangeAnimNotOverwrite(const std::string& animName, const bool isLoop);
	// 今そのアニメーションを実行中なのかどうか
	bool CheckAnimName(const std::string& anmName) const;
	bool IsAnimEnd() const;

	void SetOnDeadEvent(std::function<void()> event) { m_onDeadEvent = event; }
	// 死亡時イベント実行+Actor削除
	void Death();

	// BattleManagerが使用している死亡判定を設定する
	void SetIsDead() { m_isDead = true; }
	// BattleManagerがこれを参照して戦闘終了処理を行う
	bool IsDead() const { return m_isDead; }

	void AddVel(const Vector3& vel);
	const Vector3 GetDirXZ() const;

	// プレイヤーのポインタを返す
	// プレイヤーがいなかったらnullptrが返ってくる
	std::shared_ptr<Player> GetPlayer() const;

	// モデル回転
	void RotateY(const float rad);
	// 引数のXZ成分を見てその向きにモデルを向かせます
	void RotateVecXZ(const Vector3& vec);
	// プレイヤーの方向に向きます
	void RotateToPlayer(const float rotSpeed);
	// ノックバック計算用
	// originPos:ノックバックの中心
	// knockbackPower:ノックバックの強さ
	void KnockbackPlayer(const Vector3& originPos, const Vector3& knockbackPower);

	// ブレイクしているか
	bool IsBreak() const;
	// スタン時間を設定します
	void StartStun(const float stunTime);
	// HP割合を返す
	float GetHPRatio() const;
	// 剛健フラグを設定します
	void SetUndaunted(const bool isUndaunted);
	bool IsUndaunted() const { return m_isUndaunted; }

	// ターゲットされた
	// 攻撃を食らうまで継続
	void Targeted() { m_isTargeted = true; }
	void Untarget() { m_isTargeted = false; }
	bool IsTargeted() const { return m_isTargeted; }

	// 物理系
	void StopVel();
	void SetIsGround(const bool isGroundOrNot);
	// 打ちあがりの挙動を制御する
	void StartKnockUp();

	// 打ち下ろし攻撃を受けたときに実行
	void Meteor();

	// 攻撃前エフェクトを生成
	void GenerateCautionEffect();

	// プレイヤーと接触したか
	const bool& IsCollidePlayer() const { return m_isCollidePlayer; }

protected:

	std::shared_ptr<AnimationModel> m_model;
	// 派生クラス側で最大値を設定してね
	HitPoint m_hitPoint;
	HitPoint m_stunPoint;
	// 怯み値の蓄積
	float m_stunCharge = 0.0f;
	float m_stunTick = 0.0f;
	// 殴られているかどうか
	bool m_isTargeted = false;
	// ひるまないフラグ
	bool m_isUndaunted = false;
	// 打ちあがり物理挙動制御
	bool m_isKnockUp = false;
	// プレイヤーに当たったフラグ
	bool m_isCollidePlayer = false;
	// 重力の影響を受けないtick
	float m_hoverTick = 0.0f;

	Vector3 m_modelVibrateOffset{};
	// 振動はタイムスケールに影響されない
	float m_modelVibrateFrame = 0;

	// 死んだときに実行する関数
	std::function<void()> m_onDeadEvent;

	// ゲームマネージャに送る用
	// 死亡状態遷移時にtrueになる
	bool m_isDead  = false;

	// 初期化時に一律で貰う
	std::weak_ptr<Player> m_player;
	// Actorをすべて把握する必要が出てきてしまったので
	std::weak_ptr<ActorController> m_actors;
	// UIも把握する必要が出てしまった
	std::weak_ptr<UIController> m_ui;

	std::weak_ptr<EffekseerEffect> m_cautionEffect;
	std::weak_ptr<EffekseerEffect> m_deathEffect;

	// 敵のUIまとめた
	std::shared_ptr<EnemyUI> m_enemyUI;

protected:

	// 敵の基底クラスのUpdate
	// 毎フレーム実行してください
	void UpdateEnemy();
	// モデルを振動させる
	// 攻撃食らった時用
	// 毎フレーム実行してください
	void UpdateModelVibrate();
	// 振動を開始する
	void StartVibrate();
	void UpdateStunTick();

	// 重力とかを操作する
	void KnockUpUpdate();

	// 死亡時にエフェクトを出す
	// ボスなど個別のエフェクトを使いたいときのみこれを使う
	void GenerateDeathEffect(const std::string& name);
	// 死亡時にエフェクトを出す
	// デフォルトエフェクトバージョン
	void GenerateDeathEffect();

	// 位置補正
	void PositionCorrection();
	// エフェクト位置追従
	void DeathEffectUpdate();
};