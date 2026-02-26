#include "Canvas.h"

#include "CanvasBehavior.h"
#include "UIController.h"
#include "UIBase.h"
#include "SelectableController.h"
#include "SelectableUI.h"
#include "MyLibrary/CSV/CSVLoader.h"
#include "MyLibrary/CSV/CSVBaseData.h"

#include "Project/CSV/UIStatus.h"
#include "Project/UI/UIGenerator.h"

#include <cassert>
#include <fstream>

namespace
{
	const std::string kFileLocation = "Data/Save/";
	const std::string kFileExtension = ".csv";

	const std::string kFileHeader = "Name,Kind,PosX,PosY,Scale,Right,Left,Up,Down,EventID,ImgName";
}

void Canvas::Init(const std::string& fileName, std::unordered_map<std::string, std::function<void()>> events)
{
	m_name = fileName;

	m_selectControlelr = std::make_shared<SelectableController>();
	m_selectControlelr->Init();

	// CSVからUIを生成
	CSVLoader loader;
	auto datas = loader.LoadCSV(kFileLocation + fileName + kFileExtension, kFileHeader);

	for (auto& baseData : datas.data)
	{
		auto status = std::make_shared<UIStatus>(baseData);

		AddUI(UIGenerator::GetInstance().GenerateUI(status, events));
	}
	// Selectableの遷移先を設定
	m_selectControlelr->SetTransitions(weak_from_this());
}

void Canvas::Init(const std::string& canvasName)
{
	// UIなど生成しない
	m_name = canvasName;
	m_selectControlelr = std::make_shared<SelectableController>();
	m_selectControlelr->Init();
}

void Canvas::Update()
{
	// すべてのUIのUpdateを実行
	for (auto& ui : m_UIs)
	{
		ui->Update();
	}
	m_selectControlelr->Update();

	// Deleteされているものを消去
	std::erase_if(m_UIs, [](std::shared_ptr<UIBase> ui) { return ui->IsDeleted(); });
}

void Canvas::Draw() const
{
	// すべてのUIのDrawを実行
	for (auto& ui : m_UIs)
	{
		if (!ui->IsDraw()) continue;
		// 描画するときだけずらす
		// Offsetの実装が面倒でしたごめんなさい
		Vector2 beforePos = ui->GetPos();
		ui->SetPos(beforePos + m_pos);
		ui->Draw();
		ui->SetPos(beforePos);
	}
}

void Canvas::AddUI(std::shared_ptr<UIBase> addUI)
{
	// 重複を回避
	if (std::find(m_UIs.begin(), m_UIs.end(), addUI) != m_UIs.end()) return;

	m_UIs.push_back(addUI);

	// Selectableならそちらにも追加
	auto selectable = std::dynamic_pointer_cast<SelectableUI>(addUI);
	if (selectable)
	{
		m_selectControlelr->AddSelectable(selectable);
	}
}

void Canvas::RemoveUI(std::shared_ptr<UIBase> removeUI)
{
	// コンテナ内に指定されたインスタンスがあればそれを削除
	std::erase_if(m_UIs, [&](std::shared_ptr<UIBase> ui) { return ui == removeUI; });
}

std::shared_ptr<UIBase> Canvas::GetUI(const std::string& name)
{
	for (auto& UI : m_UIs)
	{
		// 同名のUIが見つかったら、
		if (name == UI->GetName())
		{
			// それを返す
			return UI;
		}
	}

	// 見つからなかったらnullptr
	return nullptr;
}

bool Canvas::ContainsUI(const std::string& name) const
{
	for (auto& UI : m_UIs)
	{
		// 同名のUIが見つかったら、
		if (name == UI->GetName())
		{
			// trueを返す
			return true;
		}
	}

	// でなければfalse
	return false;
}
bool Canvas::ContainsUI(const std::shared_ptr<UIBase> instance) const
{
	// FindしてEndでないかチェック
	return std::find(m_UIs.begin(), m_UIs.end(), instance) != m_UIs.end();
}

void Canvas::SavePosition()
{
#if _DEBUG
	// csvを書き出し
	printf("書き出します\n");

	std::ofstream output(kFileLocation + m_name+ kFileExtension);

	if (!output)
	{
		printf("書き出し失敗：ファイルが他のアプリで開かれている可能性が高いです\n");
		return;
	}

	// ヘッダを書き込み
	output << kFileHeader << std::endl;

	for (auto& UI : m_UIs)
	{
		auto UIStatus = UI->GetData();
		output << UIStatus->name << ","
			<< UIStatus->kind << ','
			<< UIStatus->pos.x << ','
			<< UIStatus->pos.y << ','
			<< UIStatus->scale << ','
			<< UIStatus->transitionID[0] << ','
			<< UIStatus->transitionID[1] << ','
			<< UIStatus->transitionID[2] << ','
			<< UIStatus->transitionID[3] << ','
			<< UIStatus->eventID << ','
			<< UIStatus->imgName << std::endl;
	}

	output.close();

	printf("書き出し完了\n");

#endif
}