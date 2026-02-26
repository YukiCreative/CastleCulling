#pragma once

#include "MyLibrary/CSV/CSVBaseData.h"
#include "MyLibrary/Geometry/Vector2.h"

#include <array>

// UIの情報
struct UIStatus
{
public:
	// 変換
	UIStatus(const std::vector<std::string>& base);

	// デフォルト
	UIStatus() = default;

public:

	// クラスの種類
	std::string kind = "";
	// UI個別の名
	std::string name = "";
	Vector2 pos = {};
	float scale = 1.0f;

	// ボタン用

	// 遷移先を示すコンテナのインデックス
	std::array<std::string, 4> transitionID{};
	// バインドするイベントの名前
	std::string eventID = "";
	std::string imgName = "";
};