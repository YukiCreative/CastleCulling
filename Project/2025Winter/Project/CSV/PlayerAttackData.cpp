#include "PlayerAttackData.h"
#include <cassert>

namespace
{
	constexpr int kItemNum = 21;
}

PlayerAttackData::PlayerAttackData(const CSVBaseData& base, const std::string& attackKind)
{
	assert(base.ColumnSize() == kItemNum && "要素数が合わない");

	int loadIndex = 0;

	// AttackKindがCSVに存在するかどうかチェックし、
	// その名前の行を読み込み
	bool isValidName = false;
	for (auto& attackData : base.data)
	{
		const bool equalName = attackData[0] == attackKind;
		isValidName |= equalName;
		if (equalName)
		{
			// この行を読み込む
			break;
		}

		++loadIndex;
	}
	assert(isValidName && "有効なAttackKindではありません");

	std::vector<std::string> loadData = base.data[loadIndex];
	auto it = loadData.begin();

	// CSVの左から順番に取得していきます
	// イテレータを使ったら行数は減ったけどきもくなったな 許して
	m_attackName = *it++;
	m_startAttackFrame = stof(*it++);
	m_swordAttackDuration = stof(*it++);
	m_damage = stof(*it++);
	m_hitInterval = stof(*it++);
	m_effectDuration = stof(*it++);
	m_hitStopFame = stoi(*it++);
	// ノックバックと移動のXは使わないので0
	const float tempKnockbackY = stof(*it++);
	const float tempKnockbackZ = stof(*it++);
	// ++をVector3のコンストラクタの中で使ったら想定した挙動にならなかった
	// やっぱりインクリメントを式の中で使うのはやめよう！
	m_knockbackPower = Vector3(0.0f, tempKnockbackY, tempKnockbackZ);
	const float tempMoveY = stof(*it++);
	const float tempMoveZ = stof(*it++);
	m_moveForce = Vector3(0.0f, tempMoveY, tempMoveZ);
	m_moveStart = stof(*it++);
	m_moveDuration = stof(*it++);
	m_stunPower = stof(*it++);
	m_typeAheadTick = stof(*it++);
	m_comboTick = stof(*it++);
	m_otherTransitionTick = stof(*it++);
	m_moveTransitionTick = stof(*it++);
	m_conboKind = *it++;
	m_animName = *it++;
	// 0か1で判断
	m_isHoming = static_cast<bool>(stoi(*it++));
}

SwordParam PlayerAttackData::GetSwordParam() const
{
	SwordParam result;
	result.attackDamage = m_damage;
	result.stunDamage = m_stunPower;
	result.knockBack = m_knockbackPower;
	result.hitStopFrame = m_hitStopFame;
	result.hitInterval = m_hitInterval;
	result.effectDuration = m_effectDuration;
	return result;
}

SpecialAttackParam PlayerAttackData::GetSpecialAttackParam() const
{
	SpecialAttackParam result;
	result.attackDamage = m_damage;
	result.stunDamage = m_stunPower;
	result.knockBack = m_knockbackPower;
	result.duration = m_swordAttackDuration;
	result.hitInterval = m_hitInterval;
	return result;
}
