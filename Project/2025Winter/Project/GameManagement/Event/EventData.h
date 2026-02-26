#pragma once

#include "MyLibrary/CSV/CSVBaseData.h"
#include "MyLibrary/Geometry/Vector3.h"

#include <list>
#include <string>
#include <memory>

// イベントの内容の1単位
// フェードしたりアニメーションしたりシーン遷移したり
struct EventBehavior
{
public:

	// 振る舞いの種類
	std::string kind = "";
	// kindによって変わる何らかの情報
	// 必要ないときは空になります
	std::string prompt = "";
	std::string prompt2 = "";
	// イージングとかモデルの位置に使ったり
	Vector3 pos1 = { 0.0f, 0.0f, 0.0f };
	Vector3 pos2 = { 0.0f, 0.0f, 0.0f };
	// この振る舞いの開始タイミング
	int startFrame = 0;
	// 持続時間
	int durationFrame = 0;
};

// 振る舞いをまとめたもの
struct EventDatas
{
public:
	// 変換
	EventDatas(const CSVBaseData& base);

public:

	std::list<std::shared_ptr<EventBehavior>> behaviors;
};