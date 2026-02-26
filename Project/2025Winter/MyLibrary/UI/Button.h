#pragma once
#include "MyLibrary/Geometry/Vector2.h"
#include "PressableUI.h"
#include <string>
#include <memory>
#include <functional>
#include <vector>

class Image;
struct UIStatus;

// カーソルで選べて、押せる
// 押したときに任意の関数を実行する
class Button : public PressableUI
{
public:
	Button();

	void Init(std::shared_ptr<UIStatus> data, std::function<void()> event);

	// UpdateはSelectableで定義済み

	void Draw() const override;

	void OnPress() override;

	// 選択、非選択の違いは画像の暗さで表現する
	void OnSelect() override;
	void OnDiselect() override;

	void SelectUpdate() override;
	void DiselectUpdate() override;

	void Commit() override;

	// Imageを直接いじりたいときに
	std::shared_ptr<Image> GetImage() { return m_image; }

private:

	std::function<void()> m_pressEvent;
	std::shared_ptr<Image> m_image;
};