#include "Dialog.h"

#include "MyLibrary/Utility/Game.h"
#include "MyLibrary/UI/UIBase.h"
#include "MyLibrary/UI/Button.h"
#include "MyLibrary/UI/UIController.h"
#include "MyLibrary/Core/Input.h"
#include "MyLibrary/UI/Image.h"
#include "MyLibrary/Shader/ShaderDraw.h"
#include "MyLibrary/Core/Application.h"

#include <DxLib.h>

namespace
{
	// すまん、ダイアログの画像は固定になる
	const std::string kYesImgName = "Dialog_Yes.png";
	const std::string kNoImgName = "Dialog_No.png";

	// 仮画像がでかかった　本画像は画像のサイズを小さくしたいと思いますた
	const float kScale = 0.5f;

	// 位置定数
	const Vector2 kYesImgPos = { Game::kScreenHalfWidth + 300.0f, Game::kScreenHalfHeight + 150.0f };
	const Vector2 kNoImgPos = { Game::kScreenHalfWidth - 300.0f, Game::kScreenHalfHeight+ 150.0f };

	// ダイアログのメッセージのオフセットのYの値
	constexpr int kDialogMessageOffsetY = 150;
}

bool Dialog::Dialog(const std::string& message)
{
	struct CBuff
	{
		float time;
		float alpha;
		float dammy[2];
	};

	// Buttonと同じシェーダー
	int psH = LoadPixelShader("Data/Shader/ButtonHighlight.pso");
	int cBuffH = CreateShaderConstantBuffer(sizeof(CBuff));
	CBuff* cBuff = static_cast<CBuff*>(GetBufferShaderConstantBuffer(cBuffH));
	cBuff->time = 0.5f;
	cBuff->alpha = 1.0f;
	UpdateShaderConstantBuffer(cBuffH);

	// ダイアログの画像
	std::shared_ptr<Image> yes = std::make_shared<Image>();
	yes->Init(kYesImgName);
	yes->SetScale(kScale);
	std::shared_ptr<Image> no = std::make_shared<Image>();
	no->Init(kNoImgName);
	no->SetScale(kScale);

	// これを返す
	bool result = false;

	// ちっちゃいゲームループみたいなの作る
	while (ProcessMessage() == 0)
	{
		ClearDrawScreen();

		LONGLONG beforeTime = GetNowHiPerformanceCount();

		auto& input = Input::GetInstance();

		input.Update();

		// カーソル動かす
		if (input.IsTrigger("Right") || input.IsTrigger("Left"))
		{
			result = !result;
		}

		// 決定ボタン押したら選んでる状態が返される
		if (input.IsTrigger("Submit"))
		{
			break;
		}

		DrawGraph(0, 0, Application::GetInstance().GetRT(), false);

		// 文出す
		int strWidth = GetDrawStringWidth(message.c_str(), static_cast<int>(message.size()));
		DrawString(Game::kScreenHalfWidth - static_cast<int>(strWidth * 0.5f),Game::kScreenHalfHeight - kDialogMessageOffsetY, message.c_str(), 0xffffff);

		SetShaderConstantBuffer(cBuffH, DX_SHADERTYPE_PIXEL, 4);

		// 描画
		// 選んでる画像を明るくする
		if (result)
		{
			// yesが選択されている
			Vector2 imgSize = no->GetImageScaleSize();
			SetDrawBlendMode(DX_BLENDMODE_ALPHA, 0);
			ShaderDraw::ShaderDrawGraph(kNoImgPos + imgSize * -0.5f, kNoImgPos + imgSize * 0.5f, no->GetHandle(), psH);
			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
			yes->Draw(kYesImgPos);
		}
		else
		{
			// NOが選択されている
			Vector2 imgSize = yes->GetImageScaleSize();
			SetDrawBlendMode(DX_BLENDMODE_ALPHA, 0);
			ShaderDraw::ShaderDrawGraph(kYesImgPos + imgSize * -0.5f, kYesImgPos + imgSize * 0.5f, yes->GetHandle(), psH);
			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
			no->Draw(kNoImgPos);
		}

		ScreenFlip();

		DrawFormatString(0,0, 0xffffff, "FPS:%f", GetFPS());

		// fps管理
		while (GetNowHiPerformanceCount() - beforeTime < 1.0f / Game::kFrameRate * 1000000);
	}

	// シェーダー解放
	DeleteShader(psH);
	DeleteShaderConstantBuffer(cBuffH);

	return result;
}