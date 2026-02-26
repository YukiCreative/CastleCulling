#pragma once
#include "MyLibrary/Geometry/Vector2.h"
#include "MyLibrary/Utility/RangeLimitedValue.h"
#include <memory>
#include <vector>
#include <string>
#include <unordered_map>
#include <functional>

class UIBase;
class CanvasBehavior;
class UIController;
class SelectableController;

// UIをまとめて管理したい
// UIControllerとUIの間に一枚噛ませる
// CSVから読み込んだセットを一単位として扱う
class Canvas : public std::enable_shared_from_this<Canvas>
{
public:
	// UIをCSVから生成
	void Init(const std::string& fileName, std::unordered_map<std::string, std::function<void()>> events);
	// 空のCanvasを生成
	void Init(const std::string& canvasName);

	// UIを回す
	void Update();
	void Draw() const;

	// このキャンバスにUIを追加
	void AddUI(std::shared_ptr<UIBase> addUI);
	// 削除
	void RemoveUI(std::shared_ptr<UIBase> removeUI);
	std::shared_ptr<UIBase> GetUI(const std::string& name);
	bool ContainsUI(const std::string& name) const;
	bool ContainsUI(std::shared_ptr<UIBase> instance) const;

	// Canvas内のUIを読み込んだCSVに書き出します
	void SavePosition();

	const Vector2 GetPos() const { return m_pos; }
	void SetPos(const Vector2& pos) { m_pos = pos; }

	// キャンバスのUIを描画するかどうか一括で決められる
	bool IsDraw() const { return m_isDraw; }
	void SetIsDraw(const bool isDraw) { m_isDraw = isDraw; }

	const std::string& GetName() const { return m_name; }

	std::shared_ptr<SelectableController> GetSelectableController() const { return m_selectControlelr; }

	// すべてのインスタンスの配列返す
	std::vector<std::shared_ptr<UIBase>>& GetAllUI() { return m_UIs; }

	// このインスタンスを削除
	void Delete() { m_isDeleted = true; }
	bool IsDeleted() const { return m_isDeleted; }

private:

	// キャンバスの名前
	// 読み込んだCSVファイルの名前
	std::string m_name;
	// UIはこの分の補正値を受けた値に位置する
	Vector2 m_pos;
	// UIをまとめる
	std::vector<std::shared_ptr<UIBase>> m_UIs;
	// 選択可能なUIの遷移を管理
	std::shared_ptr<SelectableController> m_selectControlelr;
	bool m_isDraw = true;
	bool m_isDeleted = false;
	// 透明度
	RangeLimitedValue<float, 0.0f, 1.0f> m_transparency;
};