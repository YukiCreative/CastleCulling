#pragma once

#include "MyLibrary/CSV/CSVBaseData.h"
#include "MyLibrary/Geometry/Vector3.h"


// ステージのトリガーのデータ
struct StageTriggerData
{
public:
	// 変換
	StageTriggerData(const std::vector<std::string>& base);

public:

	Vector3 pos;
	Vector3 rotate;
	Vector3 scale;
	// マップのキーとして使う
	std::string eventName;
};