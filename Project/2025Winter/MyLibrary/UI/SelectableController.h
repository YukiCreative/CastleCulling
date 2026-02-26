#pragma once
#include <vector>
#include <list>
#include <string>
#include <memory>
#include <unordered_map>
#include "MyLibrary/Geometry/Vector2.h"

class SelectableUI;
class PressableUI;
class NoSelectUI;
struct UIStatus;
class UIBase;
class Canvas;

// ISelectableを継承したUIを管理する
// IPushableを持っているUIには押下処理も担当
class SelectableController
{
public:
	SelectableController();
	~SelectableController();

	void Init();
	// 今存在しているSelectableの遷移を設定する
	void SetTransitions(std::weak_ptr<Canvas> canvas);

	// 入力からどのボタンを選択しているかを変えたりする
	void Update();

	// 追加
	void AddSelectable(std::shared_ptr<SelectableUI> addUI);

	// 名前で指定
	void SelectUI(const std::string& id);
	// 何も選んでいない状態になる
	void ExitFocus();

	// カーソルがUIを選んでいるか
	// UIを操作中、プレイヤーを操作できなくする時の確認に使える
	bool IsSelectingUI() const;

	bool IsContain(const std::string& name) const;

private:

	std::vector<std::shared_ptr<SelectableUI>> m_selectables;
	std::weak_ptr<SelectableUI> m_nowSelectUI;
	// 非フォーカス時を表すUIを作る
	std::shared_ptr<NoSelectUI> m_noSelect;
	// 同じ方向に入力し続けたら動く仕様のタイマー
	int m_cursorMoveTimer;
	Vector2 m_inputDirLastMove;

private:

	void MoveSelect(const Vector2& inputAxis);

	bool CheckCanMove(const Vector2& inputAxis) const;

	// 名前に合致するものを返します
	// どうせ自分しか使わないので参照が無かった時はエラーを出します
	std::shared_ptr<SelectableUI> GetSelectable(const std::string& name) const;
};