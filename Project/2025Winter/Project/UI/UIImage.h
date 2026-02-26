#pragma once
#include "MyLibrary/UI/UIBase.h"
#include "MyLibrary/UI/Image.h"

// 画像だけ表示してなにもしないUI
class UIImage : public UIBase
{
public:

	UIImage();

	// CSV生成
	void Init(std::shared_ptr<UIStatus> data);
	// 手動生成
	// ユースケース上初期位置やスケールは必要ないと判断
	void Init(const std::string& uiName, const std::string& imgName);

	void Update() override;
	void Draw() const override;

	void SetGraph(const std::string& imgName);
	// 画像を外部からいじりたい時に取得する
	std::shared_ptr<Image> GetImage() { return m_image; }

	void Commit() override;

private:

	std::shared_ptr<Image> m_image;

};

