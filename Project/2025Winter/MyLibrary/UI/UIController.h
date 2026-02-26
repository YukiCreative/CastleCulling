#pragma once
#include <memory>
#include <vector>
#include <unordered_map>
#include <string>
#include <functional>

class UIBase;
class UIPositionLoader;
class SelectableController;
class Canvas;
class CanvasBehavior;

// UIをまとめます
class UIController : public std::enable_shared_from_this<UIController>
{
public:
	UIController();
	
	void Init(const std::string& sceneName, std::unordered_map<std::string, std::function<void()>> eventList);

	void Update();
	void Draw() const;

	bool IsEditing() const;

	// CSVからCanvasを生成
	std::shared_ptr<Canvas> LoadCanvas(const std::string& path);

	void SetVisibility(const bool visibleOrNot)
	{
		m_isVisible = visibleOrNot;
	}

	// 名前からUIを検索
	// 全Canvasを捜査しているのでちょっと重いかも
	std::shared_ptr<UIBase> GetUI(const std::string& name);

	// Canvasを検索して返す
	// なければassertを出します
	std::shared_ptr<Canvas> GetCanvas(const std::string& name);

	// 新しい空のCanvasを作る
	// 同名のものも存在できるが、取得ができなくなるので注意
	std::shared_ptr<Canvas> CreateCanvas(const std::string& canvasName);

private:

	std::vector<std::shared_ptr<Canvas>> m_canvas;

	using UpdateState_t = void (UIController::*)();
	UpdateState_t m_update;
	using DrawState_t = void (UIController::*)()const;
	DrawState_t m_draw;
	// UIエディットモードでの選択中のCanvas
	size_t m_selectedCanvasIndex = 0;
	// 参照中のUI
	size_t m_selectedUIIndex = 0;
	// UIEditModeで、UIを選択中かどうか
	bool m_isSelectUI = false;
	// 参照するUI配置データのパス
	std::string m_sceneLoadPath;

	// UIにバインドするイベント
	std::unordered_map<std::string, std::function<void()>> m_events;

	// 可視性
	bool m_isVisible = true;

private:

	void NormalUpdate();
	void EditUpdate();

	void NormalDraw() const;
	void EditDraw() const;

	// どちらかを操作する

	void CanvasEdit();
	void UIEdit();

	// Edit用
	
	// 今選択しているCanvasのインスタンスを返す
	std::shared_ptr<Canvas> GetSelectedCanvas() const;
	// 今選択しているCanvasからIndexでUIを取得
	std::shared_ptr<UIBase> GetSelectedUI() const;
};