#include "SelectableUI.h"
#include "Canvas.h"

#include "Project/CSV/UIStatus.h"

#include <cassert>
#include <DxLib.h>

namespace
{
	const std::string kPSPath = "Data/Shader/ButtonHighlight.pso";

	constexpr float kSelectBright = 1.0f;
	constexpr float kDiselectBright = 0.5f;
	// 255に掛けたら1になる係数
	constexpr float kAlphaMult = 0.00392156f;
}

SelectableUI::SelectableUI() :
	m_update(&SelectableUI::DiselectUpdate)
{
}

int SelectableUI::s_highLightPSH = -1;

void SelectableUI::Init()
{
	// とりあえず自分に遷移
	// 自分に遷移=遷移しない
	m_rightUI = weak_from_this();
	m_leftUI  = weak_from_this();
	m_upUI    = weak_from_this();
	m_downUI  = weak_from_this();

	// シェーダ読み込み
	s_highLightPSH = LoadPixelShader(kPSPath.c_str());

	m_cBuffH = CreateShaderConstantBuffer(sizeof(CBuffer));
	m_cBuff = static_cast<CBuffer*>(GetBufferShaderConstantBuffer(m_cBuffH));
	m_cBuff->bright = kDiselectBright;
	UpdateShaderConstantBuffer(m_cBuffH);
}

void SelectableUI::SetTransition(std::weak_ptr<Canvas> canvas)
{
	// 遷移先に指定されたUIが存在してるかチェック
	for (auto& name : m_data->transitionID)
	{
		// Noneは例外
		if (name == "None") continue;

		// 無かったら
		if (!canvas.lock()->ContainsUI(name))
		{
			assert(false && "遷移先に指定されたUIがありません");
			// 仕方ないのでreturn
			return;
		}
	}

	if (m_data->transitionID[0] != "None")
	{
		std::shared_ptr<SelectableUI> selectUI = std::dynamic_pointer_cast<SelectableUI>(canvas.lock()->GetUI(m_data->transitionID[0]));
		if (selectUI)
		{
			SetRightUI(selectUI);
		}
		else
		{
			assert(false && "SelectableでないUIのIDが遷移先に指定されました");
		}
	}
	if (m_data->transitionID[1] != "None")
	{
		std::shared_ptr<SelectableUI> selectUI = std::dynamic_pointer_cast<SelectableUI>(canvas.lock()->GetUI(m_data->transitionID[1]));
		if (selectUI)
		{
			SetLeftUI(selectUI);
		}
		else
		{
			assert(false && "SelectableでないUIのIDが遷移先に指定されました");
		}
	}
	if (m_data->transitionID[2] != "None")
	{
		std::shared_ptr<SelectableUI> selectUI = std::dynamic_pointer_cast<SelectableUI>(canvas.lock()->GetUI(m_data->transitionID[2]));
		if (selectUI)
		{
			SetUpUI(selectUI);
		}
		else
		{
			assert(false && "SelectableでないUIのIDが遷移先に指定されました");
		}
	}
	if (m_data->transitionID[3] != "None")
	{
		std::shared_ptr<SelectableUI> selectUI = std::dynamic_pointer_cast<SelectableUI>(canvas.lock()->GetUI(m_data->transitionID[3]));
		if (selectUI)
		{
			SetDownUI(selectUI);
		}
		else
		{
			assert(false && "SelectableでないUIのIDが遷移先に指定されました");
		}
	}

}

void SelectableUI::DeletePSH()
{
	DeleteShader(s_highLightPSH);
}
