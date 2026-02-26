#include "SelectableController.h"

#include "MyLibrary/Core/Input.h"
#include "MyLibrary/Sound/SoundManager.h"

#include "Project/CSV/UIStatus.h"

#include "SelectableUI.h"
#include "PressableUI.h"
#include "NoSelectUI.h"
#include <cassert>
#include <algorithm>

namespace
{
	constexpr float kButtonPosMoveThreshold = 0.5f;
	constexpr int kCursorMoveInterval = 20;
	constexpr int kAxisDirThreshold = 45;

	const std::string kSerectSound = "ButtonSelect.mp3";
}

SelectableController::SelectableController() :
	m_cursorMoveTimer(0),
	m_inputDirLastMove(0,0)
{
	// 非選択状態を作っておく
	m_noSelect = std::make_shared<NoSelectUI>();
	m_noSelect->Init();
	m_nowSelectUI = m_noSelect;
}

SelectableController::~SelectableController()
{
}

void SelectableController::Init()
{

}

void SelectableController::SetTransitions(std::weak_ptr<Canvas> canvas)
{
	for (auto& selectable : m_selectables)
	{
		selectable->SetTransition(canvas);
	}
}

void SelectableController::Update()
{
	auto& input = Input::GetInstance();
	--m_cursorMoveTimer;
	Vector2 inputAxis = input.GetLeftInputAxisIncludePOV();

	// 選択ボタンの移動処理
	MoveSelect(inputAxis);

	// ボタン押したときの処理
	if (Input::GetInstance().IsTrigger("Submit"))
	{
		// 押せるやつか確かめる
		std::shared_ptr<PressableUI> pressUI = std::dynamic_pointer_cast<PressableUI>(m_nowSelectUI.lock());
		if (pressUI != nullptr)
		{
			pressUI->OnPress();
		}
		// すぐにシーン遷移するかもしれないのでreturnしとく
		return;
	}
}

void SelectableController::AddSelectable(std::shared_ptr<SelectableUI> ui)
{
	// 重複を回避はAddUIで行っているのでこっちではしない

	m_selectables.push_back(ui);
}

void SelectableController::SelectUI(const std::string& id)
{
	// 存在するか
	if (!IsContain(id))
	{
		assert(false && "SelectUIで選択しようとしたUIがありませんでした");
		return;
	}

	m_nowSelectUI.lock()->OnDiselect();
	m_nowSelectUI.lock()->InvertState();
	m_nowSelectUI = GetSelectable(id);
	m_nowSelectUI.lock()->OnSelect();
	m_nowSelectUI.lock()->InvertState();
}

void SelectableController::ExitFocus()
{
	m_nowSelectUI.lock()->OnDiselect();
	m_nowSelectUI.lock()->InvertState();
	m_nowSelectUI = m_noSelect;
}

bool SelectableController::IsSelectingUI() const
{
	return m_nowSelectUI.lock() != m_noSelect;
}

bool SelectableController::IsContain(const std::string& name) const
{
	for (auto& selectable : m_selectables)
	{
		if (selectable->GetName() == name)
		{
			return true;
		}
	}

	return false;
}

void SelectableController::MoveSelect(const Vector2& inputAxis)
{
	if (!CheckCanMove(inputAxis))
	{
		//printf("動けなかった\n");
		return;
	}

	Vector2 inputDir(0, 0);
	std::weak_ptr<SelectableUI> beforeUI = m_nowSelectUI;
	// axisを取ってフォーカスの位置をずらす
	if (inputAxis.x > kButtonPosMoveThreshold)
	{
		m_nowSelectUI = m_nowSelectUI.lock()->RightUI();
		++inputDir.x;
	}
	else if (inputAxis.x < -kButtonPosMoveThreshold)
	{
		m_nowSelectUI = m_nowSelectUI.lock()->LeftUI();
		--inputDir.x;
	}
	if (inputAxis.y > kButtonPosMoveThreshold)
	{
		m_nowSelectUI = m_nowSelectUI.lock()->DownUI();
		++inputDir.y;
	}
	else if (inputAxis.y < -kButtonPosMoveThreshold)
	{
		m_nowSelectUI = m_nowSelectUI.lock()->UpUI();
		--inputDir.y;
	}

	// ここで何も変わっていなかったら処理終わり
	if (m_nowSelectUI.lock() == beforeUI.lock()) return;

	// 今の入力を記憶
	m_inputDirLastMove = inputDir;

	// 新しく選択されたボタンに選ばれたメッセージを送信
	m_nowSelectUI.lock()->OnSelect();
	m_nowSelectUI.lock()->InvertState();
	// 元のボタンは通常状態に戻るように連絡
	beforeUI.lock()->OnDiselect();
	beforeUI.lock()->InvertState();
	// タイマーを設定
	m_cursorMoveTimer = kCursorMoveInterval;
	// ついでに音
	SoundManager::GetInstance().Play(kSerectSound);
}

bool SelectableController::CheckCanMove(const Vector2& inputAxis) const
{
	// 条件
	// 　前の有効な入力方向と同じ方向（入力なし以外）に入力していたら、
	//　 その方向に入力を初めて一定時間が経過していないといけない
	// 前のフレームと方向が違うならそのまま入力を通す
	// 入力方向は360度を上下左右で分割した四つ

	Vector2 beforeInputAxis = Input::GetInstance().GetBeforeLeftInputAxisIncludePOV();

	// 前回入力していない時はTrueでいいよ
	if (beforeInputAxis.x == 0 && beforeInputAxis.y == 0)
	{
		return true;
	}

	if (abs(inputAxis.RerativeAngle(m_inputDirLastMove)) > 30) return true;

	if (m_cursorMoveTimer <= 0) return true;

	return false;
}

std::shared_ptr<SelectableUI> SelectableController::GetSelectable(const std::string& name) const
{
	// 条件に合う要素があるかチェック
	auto result = std::find_if(m_selectables.begin(), m_selectables.end(), [&name](std::shared_ptr<SelectableUI> ui) {return ui->GetName() == name; });

	// あれば
	if (result != m_selectables.end())
	{
		// それ返す
		return (*result);
	}
	else
	{
		// なければデバッグビルドならエラー出る
		assert(false && "名前に合致するインスタンスがありませんでした");
		return nullptr;
	}
}
