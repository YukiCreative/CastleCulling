#pragma once

#include "MyLibrary/CSV/CSVBaseData.h"
#include "MyLibrary/Geometry/Vector3.h"


// 剣に渡すための情報をまとめます
// AttackData全部渡しても半分くらい使わないし
struct SwordParam
{
public:

	float attackDamage = 0.0f;
	float stunDamage = 0.0f;
	float hitInterval = 0.0f;
	float effectDuration = 0.0f;
	Vector3 knockBack = Vector3::Zero();
	int hitStopFrame = 0;
};

// 必殺技に渡すデータ
struct SpecialAttackParam
{
public:

	float attackDamage = 0.0f;
	float stunDamage = 0.0f;
	float duration = 0.0f;
	float hitInterval = 0.0f;
	Vector3 knockBack = Vector3::Zero();
};

struct PlayerAttackData
{
public:
	PlayerAttackData(const CSVBaseData& base, const std::string& attackKind);

	// 剣に渡すデータに変換
	SwordParam GetSwordParam() const;
	// 必殺技データに変換
	SpecialAttackParam GetSpecialAttackParam() const;

public:

	// 自分の名前
	std::string m_attackName = "";
	// 剣の当たり判定の開始フレーム
	float m_startAttackFrame = 0.0f;
	// 剣の当たり判定の持続時間
	float m_swordAttackDuration = 0.0f;
	// ダメージ
	float m_damage = 0.0f;
	// 攻撃の連続ヒット間隔
	float m_hitInterval = 0.0f;
	// エフェクトの効果時間
	float m_effectDuration;
	// ヒットストップの時間
	// タイムスケールでずれてほしくないのでフレーム単位で設定
	int m_hitStopFame = 0;
	// 移動力
	Vector3 m_moveForce = Vector3::Zero();
	// 移動開始時間
	float m_moveStart = 0.0f;
	// 移動継続時間
	float m_moveDuration = 0.0f;
	// ノックバック
	Vector3 m_knockbackPower = Vector3::Zero();
	// 気絶値
	float m_stunPower = 0.0f;
	// 全行動共通の先行入力Tick
	float m_typeAheadTick = 0.0f;
	// 次の攻撃の派生開始Tick
	float m_comboTick = 0.0f;
	// 回避、ジャンプの派生可能Tick
	float m_otherTransitionTick = 0.0f;
	// 移動の派生Tick
	float m_moveTransitionTick = 0.0f;
	// コンボ可能なら、次の攻撃の種類
	std::string m_conboKind = "";
	// アニメーションの種類
	std::string m_animName = "";
	// 追尾するかどうか
	bool m_isHoming = false;
};