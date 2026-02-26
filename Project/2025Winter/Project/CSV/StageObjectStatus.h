#pragma once
#include "MyLibrary/Geometry/Vector3.h"
#include <vector>
#include <string>

// ステージにオブジェクトを配置するためのデータ
struct StageObjectStatus
{
public:
	// 変換コンストラクタ
	StageObjectStatus(std::vector<std::string>& baseData);

public:

	std::string kind;
	Vector3 pos;
	Vector3 euler;
	Vector3 scale;
	// モデルのパスとかエフェクトパスとか
	std::string path;
};