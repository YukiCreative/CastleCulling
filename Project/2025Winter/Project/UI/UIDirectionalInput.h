#pragma once

#include "MyLibrary/Geometry/Vector2.h"
#include "MyLibrary/UI/SelectableUI.h"
#include <string>
#include <memory>
#include <functional>
#include <vector>

class Image;
struct UIStatus;

// 方向入力時にイベントが走る
class UIDirectionalInput : public SelectableUI
{
public:

	void Init(std::shared_ptr<UIStatus> data, std::unordered_map<std::string, std::function<void()>> eventList);

	// UpdateはSelectableで定義済み

	void Draw() const override;

	// 選択、非選択の違いは画像の暗さで表現する
	void OnSelect() override;
	void OnDiselect() override;

	void SelectUpdate() override;
	void DiselectUpdate() override;

	void Commit() override;

	// Imageを直接いじりたいときに
	std::shared_ptr<Image> GetImage() { return m_image; }

private:

	std::array<std::function<void()>, 4> m_events;
	std::shared_ptr<Image> m_image;
};