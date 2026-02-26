#include "EventData.h"

EventDatas::EventDatas(const CSVBaseData& base)
{
	// 行ごとに構造体に分けて配列に入れていく
	for (auto& row : base.data)
	{
		std::shared_ptr<EventBehavior> behavior = std::make_shared<EventBehavior>();
		behavior->kind = row[0];
		behavior->prompt = row[1];
		behavior->prompt2 = row[2];
		behavior->startFrame = stoi(row[3]);
		behavior->durationFrame = stoi(row[4]);
		behavior->pos1.x = stof(row[5]);
		behavior->pos1.y = stof(row[6]);
		behavior->pos1.z = stof(row[7]);
		behavior->pos2.x = stof(row[8]);
		behavior->pos2.y = stof(row[9]);
		behavior->pos2.z = stof(row[10]);
		behaviors.emplace_back(behavior);
	}

	// この配列を回してイベントを実行していく
}
