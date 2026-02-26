#pragma once
#include "MyLibrary/Geometry/Vector3.h"
#include <vector>
#include <string>

// 戦闘配置データ
struct BattleObjectStatus
{
public:
	// 変換コンストラクタ
	BattleObjectStatus(std::vector<std::string>& baseData);

public:

	std::string kind;
	Vector3 pos;
	Vector3 euler;
	Vector3 scale;
};