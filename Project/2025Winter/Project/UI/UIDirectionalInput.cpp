#include "UIDirectionalInput.h"

#include "MyLibrary/UI/Image.h"
#include "MyLibrary/Shader/ShaderDraw.h"
#include "MyLibrary/Core/Input.h"

#include "Project/CSV/UIStatus.h"

namespace
{
	const std::string kRightEventPrefix = "Right";
	const std::string kLeftEventPrefix  = "Left";
	const std::string kUpEventPrefix    = "Up";
	const std::string kDownEventPrefix  = "Down";

	constexpr float kSelectBright = 1.0f;
	constexpr float kDiselectBright = 0.5f;
	// 255に掛けたら1になる係数
	constexpr float kAlphaMult = 0.00392156f;
}

void UIDirectionalInput::Init(std::shared_ptr<UIStatus> data, std::unordered_map<std::string, std::function<void()>> eventList)
{
	m_data = data;
	m_image = std::make_shared<Image>();
	m_image->Init(data->imgName);
	m_image->SetScale(data->scale);

	// 遷移先初期化
	SelectableUI::Init();

	// 不透明に
	m_image->SetImageBlendParam(255.0f);

	// イベントリストから自分の必要なイベントを探して割り当てる
	// CSVのEventIDは一つだけど
	if (eventList.contains(kRightEventPrefix + data->eventID))
	{
		m_events[0] = eventList[kRightEventPrefix + data->eventID];
	}
	else
	{
		m_events[0] = nullptr;
	}

	if (eventList.contains(kLeftEventPrefix + data->eventID))
	{
		m_events[1] = eventList[kLeftEventPrefix + data->eventID];
	}
	else
	{
		m_events[1] = nullptr;
	}

	if (eventList.contains(kUpEventPrefix + data->eventID))
	{
		m_events[2] = eventList[kUpEventPrefix + data->eventID];
	}
	else
	{
		m_events[2] = nullptr;
	}

	if (eventList.contains(kDownEventPrefix + data->eventID))
	{
		m_events[3] = eventList[kDownEventPrefix + data->eventID];
	}
	else
	{
		m_events[3] = nullptr;
	}
}

void UIDirectionalInput::Draw() const
{
	// 定数バッファの透明度を更新
	if (m_image->GetBlendParam() > 0.0f)
	{
		m_cBuff->alpha = m_image->GetBlendParam() / 255;
	}
	else
	{
		m_cBuff->alpha = 0.0f;
	}
	UpdateShaderConstantBuffer(m_cBuffH);

	// 定数バッファを準備
	SetShaderConstantBuffer(m_cBuffH, DX_SHADERTYPE_PIXEL, 4);

	const Vector2 imgSize = m_image->GetImageScaleSize();

	SetDrawBlendMode(DX_BLENDMODE_ALPHA, 255);
	ShaderDraw::ShaderDrawGraph(m_data->pos - imgSize * 0.5f, m_data->pos + imgSize * 0.5f, m_image->GetHandle(), s_highLightPSH);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, -1);
}

void UIDirectionalInput::OnSelect()
{
	// 画像を明るくする(元に戻す)
	m_cBuff->bright = kSelectBright;
	UpdateShaderConstantBuffer(m_cBuffH);
}

void UIDirectionalInput::OnDiselect()
{
	// 画像を暗くする
	m_cBuff->bright = kDiselectBright;
	UpdateShaderConstantBuffer(m_cBuffH);
}

void UIDirectionalInput::SelectUpdate()
{
	// 方向入力を検知してイベントを流す
	// Selectableの処理も同時に走っているので、選択方向に別のSelectasbleがあればそっちに遷移してしまうので注意
	// イベントは一回流れるけど

	auto& input = Input::GetInstance();

	if (input.IsTrigger("Right"))
	{
		// 実行する処理が存在したら
		if (m_events[0])
		{
			// 実行
			m_events[0]();
			return;
		}
	}

	if (input.IsTrigger("Left"))
	{
		// 実行する処理が存在したら
		if (m_events[1])
		{
			// 実行
			m_events[1]();
			return;
		}
	}

	if (input.IsTrigger("Up"))
	{
		// 実行する処理が存在したら
		if (m_events[2])
		{
			// 実行
			m_events[2]();
			return;
		}
	}

	if (input.IsTrigger("Down"))
	{
		// 実行する処理が存在したら
		if (m_events[3])
		{
			// 実行
			m_events[3]();
			return;
		}
	}
}

void UIDirectionalInput::DiselectUpdate()
{
	// 何もしない
}

void UIDirectionalInput::Commit()
{
	// スケール
	m_image->SetScale(m_data->scale);
}
