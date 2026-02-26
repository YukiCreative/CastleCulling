#pragma once
#include "MyLibrary/Utility/StateMachine.h"
#include "MyLibrary/Geometry/Vector3.h"
#include "Project/CSV/PlayerAttackData.h"
#include <string>
#include <unordered_map>
#include <functional>
#include <vector>

class Player;
struct PlayerAttackData;
class Enemy;

// 剣を振る攻撃で共通している処理をまとめました
class PlayerAttackState : public StateNode<Player>
{
public:

	// 引数なしは特殊攻撃クラス
	PlayerAttackState();
	// 基本は攻撃の種類を設定する
	PlayerAttackState(const std::string& comboKind);

	void OnEntry() override final;
	void OnUpdate() override final;
	void OnLeave() override final;

private:

	std::shared_ptr<PlayerAttackData> m_attackData;
	std::string m_attackKind = "";

	std::weak_ptr<Enemy> m_targetEnemy;
	// 敵がいるときに使用される、移動方向のベクトル
	Vector3 m_moveVec;

	// 攻撃する前の速度
	Vector3 m_beforeAttackVel;

	// 先行入力したか
	bool m_isTypeAhead = false;
	// 移動を完了したか
	bool m_isCompleteMove = false;
	// 攻撃の自動派生を使わない
	bool m_isSkillAttack = false;

	// 攻撃の個別の初期化処理
	// 存在しないものもある
	// 状態が遷移したらtrueを返す
	std::unordered_map<std::string, std::function<void()>> m_attackInits;

	// 各攻撃の個別更新処理
	// 上に同じ
	std::unordered_map<std::string, std::function<bool()>> m_attackUpdates;

private:

	// (攻撃以外の)状態遷移可能ポリシー
	bool CanOtherTransition() { return m_tick > m_attackData->m_otherTransitionTick; }
	bool CanAttackTransition() { return m_tick > m_attackData->m_comboTick; }
	bool CanMoveTransition() { return m_tick > m_attackData->m_moveTransitionTick; }

	// イベントの初期化処理を分けた
	void InitEvent();

	// 攻撃の処理を書く
	void InitAttackFucntions();

	// 攻撃対象を選ぶ処理を分けた
	void SerchTargetEnemy();

	void AttackMove();

	// 今の状況から自動でスキルの種類を返す
	std::string DecideSkillKind();

	// 空中攻撃独自の攻撃処理をまとめた
	void AirAttackInit();
	bool AirAttackUpdate();

	// 敵の方向に向きを変える(XZ)
	void RotateTowardsEnemy();
};