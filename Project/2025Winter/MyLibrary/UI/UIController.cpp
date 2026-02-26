#include "UIController.h"

#include "SelectableController.h"
#include "UIBase.h"
#include "Canvas.h"
#include "SelectableUI.h"

#include "MyLibrary/Core/Input.h"
#include "MyLibrary/Utility/Color.h"
#include "MyLibrary/Time/TimeScale.h"

#include "Project/UI/UIGenerator.h"

#include <cassert>
#include <DxLib.h>
#include <fstream>
#include <string>

namespace
{
	constexpr float kEditUIMoveSpeed = 3.0f;
	constexpr float kScaleEditSpeed = 0.1f;
}

UIController::UIController() :
	m_update(&UIController::NormalUpdate),
	m_draw(&UIController::NormalDraw)
{
}

void UIController::Init(const std::string& sceneName, std::unordered_map<std::string, std::function<void()>> eventList)
{
	// イベントをこれに初期化
	// 問題が出たら追加に変えよう
	m_events = eventList;

	LoadCanvas(sceneName);
}

void UIController::Update()
{
	(this->*m_update)();
}

void UIController::Draw() const
{
	if (m_isVisible)
	{
		(this->*m_draw)();
	}
}

bool UIController::IsEditing() const
{
	return m_update == &UIController::EditUpdate;
}

std::shared_ptr<Canvas> UIController::LoadCanvas(const std::string& path)
{
	// Canvas生成
	auto canvas = std::make_shared<Canvas>();
	canvas->Init(path, m_events);

	m_canvas.push_back(canvas);

	return canvas;
}

std::shared_ptr<UIBase> UIController::GetUI(const std::string& name)
{
	for (auto& canvas : m_canvas)
	{
		auto result = canvas->GetUI(name);
		// 有効なインスタンスが帰ってきたら
		if (result)
		{
			// それを返す
			return result;
		}
	}

	// 見つからなかったとき
	// デバッグ時はエラーが出るようにする
	assert(false && "指定されたUIが見つからなかった");
	return nullptr;
}

std::shared_ptr<Canvas> UIController::GetCanvas(const std::string& name)
{
	// 名前が合致する要素を取り出し
	auto result = std::find_if(m_canvas.begin(), m_canvas.end(), [&name](std::shared_ptr<Canvas> canvas) { return canvas->GetName() == name; });

	// 返す ないときはassert
	assert(result != m_canvas.end() && "指定名のCanvasが見つからなかった");

	return *result;
}

std::shared_ptr<Canvas> UIController::CreateCanvas(const std::string& canvasName)
{
	// 生成
	auto canvas = std::make_shared<Canvas>();
	// 初期化
	canvas->Init(canvasName);

	m_canvas.push_back(canvas);

	return canvas;
}

void UIController::NormalUpdate()
{
	for (auto& canvas : m_canvas)
	{
		canvas->Update();
	}
	// DeleteされたCanvasを消去
	std::erase_if(m_canvas, [](std::shared_ptr<Canvas> canvas) { return canvas->IsDeleted(); });

#if _DEBUG
	if (Input::GetInstance().IsTrigger("GoEdit"))
	{
		// TimeScaleを0に
		TimeScale::GetInstance().SetTimeScale(0.0f);
		m_update = &UIController::EditUpdate;
		m_draw = &UIController::EditDraw;
		m_selectedCanvasIndex = 0;
		printf("Editモードに入りました。\n");
		printf(" CanvasやUIの生成座標をいじれます\n");
		printf(" Tab  　　：編集するCanvas/UIの変更\n");
		printf(" Enter　　：Canvas⇔UI選択変更\n");
		printf(" 矢印 　　：移動\n");
		printf(" PGUP/PGDN：拡大縮小\n");
		printf(" End　　　：位置書き出し\n");
		return;
	}
#endif
}

void UIController::EditUpdate()
{
	// 編集モード
	auto& input = Input::GetInstance();

	if (input.IsTrigger("GoEdit"))
	{
		// 元に戻る
		m_update = &UIController::NormalUpdate;
		m_draw = &UIController::NormalDraw;
		// TimeScaleを1に
		TimeScale::GetInstance().SetTimeScale(1.0f);
		return;
	}

	if (m_canvas.empty()) return;

	if (m_isSelectUI)
	{
		UIEdit();
	}
	else
	{
		CanvasEdit();
	}

	// 保存キーを押したら今選択しているCanvasのUI座標を保存
	if (input.IsTrigger("EditSave"))
	{
		GetSelectedCanvas()->SavePosition();
	}
}

void UIController::NormalDraw() const
{
	for (auto& canvas : m_canvas)
	{
		if (!canvas->IsDraw()) continue;
		canvas->Draw();
	}
}

void UIController::EditDraw() const
{
	if (m_canvas.empty()) return;

	for (auto& canvas : m_canvas)
	{
		// UIの非表示設定は無視する
		canvas->Draw();
	}

	DrawString(500, 30, "Editモードです", 0xffffff);
	DrawFormatString(500, 45, 0xffffff, "選択中のCanvas：%s", GetSelectedCanvas()->GetName().c_str());
	DrawFormatString(500, 60, 0xffffff, "Canvas補正値  ：%02f,%02f", GetSelectedCanvas()->GetPos().x, GetSelectedCanvas()->GetPos().y);
	// 選んでるかどうかで表示を変える
	if (m_isSelectUI)
	{
		DrawFormatString(500, 75, 0xffffff, "選択中のUI    ：%s", GetSelectedUI()->GetName().c_str());
		DrawFormatString(500, 90, 0xffffff, "UI位置        ：%02f,%02f", GetSelectedUI()->GetPos().x, GetSelectedUI()->GetPos().y);
	}
	else
	{
		DrawFormatString(500, 75, 0xffffff, "選択中のUI    ：%s", "なし");
	}
}

void UIController::CanvasEdit()
{
	Input& input = Input::GetInstance();
	// ひとまずCanvasの選択と移動のみ実装

		// Canvas→UIへ
	if (input.IsTrigger("EnterUI"))
	{
		m_isSelectUI = true;
		// Canvasの最初のUIのIndex
		m_selectedUIIndex = 0;
	}

	// 次のUIを選ぶ
	if (input.IsTrigger("SelectEditUI"))
	{
		m_selectedCanvasIndex++;
		// 端まで来たらループ
		if (m_selectedCanvasIndex >= m_canvas.size())
		{
			m_selectedCanvasIndex = 0;
		}
	}

	const Vector2& nowPos = GetSelectedCanvas()->GetPos();
	Vector2 nextPos;

	// 十字キーで移動
	if (input.IsPressed("Up"))
	{
		nextPos = { 0, -kEditUIMoveSpeed };
	}
	if (input.IsPressed("Down"))
	{
		nextPos += {0, kEditUIMoveSpeed};
	}
	if (input.IsPressed("Left"))
	{
		nextPos += {-kEditUIMoveSpeed, 0};
	}
	if (input.IsPressed("Right"))
	{
		nextPos += {kEditUIMoveSpeed, 0};
	}

	GetSelectedCanvas()->SetPos(nowPos + nextPos);
}

void UIController::UIEdit()
{
	auto& input = Input::GetInstance();

	// UI→Canvasへ戻る
	if (input.IsTrigger("EnterUI"))
	{
		m_isSelectUI = false;
	}

	// 次のUIを選ぶ
	if (input.IsTrigger("SelectEditUI"))
	{
		m_selectedUIIndex++;
		// 端まで来たらループ
		if (m_selectedUIIndex >= GetSelectedCanvas()->GetAllUI().size())
		{
			m_selectedUIIndex = 0;
		}
	}

	const Vector2& nowPos = GetSelectedUI()->GetPos();
	Vector2 nextPos;

	// 十字キーで移動
	if (input.IsPressed("Up"))
	{
		nextPos = { 0, -kEditUIMoveSpeed };
	}
	if (input.IsPressed("Down"))
	{
		nextPos += {0, kEditUIMoveSpeed};
	}
	if (input.IsPressed("Left"))
	{
		nextPos += {-kEditUIMoveSpeed, 0};
	}
	if (input.IsPressed("Right"))
	{
		nextPos += {kEditUIMoveSpeed, 0};
	}

	GetSelectedUI()->SetPos(nowPos + nextPos);

	// 拡縮
	if (CheckHitKey(KEY_INPUT_PGUP))
	{
		GetSelectedUI()->SetScale(GetSelectedUI()->GetScale() + kScaleEditSpeed);
		GetSelectedUI()->Commit();
	}
	if (CheckHitKey(KEY_INPUT_PGDN))
	{
		GetSelectedUI()->SetScale(GetSelectedUI()->GetScale() - kScaleEditSpeed);
		GetSelectedUI()->Commit();
	}
}

std::shared_ptr<Canvas> UIController::GetSelectedCanvas() const
{
	return m_canvas[m_selectedCanvasIndex];
}

std::shared_ptr<UIBase> UIController::GetSelectedUI() const
{
	return GetSelectedCanvas()->GetAllUI()[m_selectedUIIndex];
}
