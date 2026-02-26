#include "Input.h"

#include "MyLibrary/CSV/CSVLoader.h"
#include "MyLibrary/CSV/CSVBaseData.h"
#include "MyLibrary/CSV/CSVCreator.h"

#include <cassert>
#include <DxLib.h>

namespace
{
	// トリガー入力の遊び
	constexpr int kPadTriggerThreshold = 10;

	// 基本の入力情報が書かれたファイルパス
	const std::string kEventFilePath = "Data/Save/InputEvents.csv";

	// 入力イベントのCSVのヘッダ
	const std::string kHeader = "EventName,PeriType,Code";

	// 列の要素数
	constexpr int kColumnSize = 3;
}

Input::Input() :
	m_keyInput(),
	m_beforeKeyInput(),
	m_leftInputAxis(),
	m_beforeLeftInputAxis(),
	m_inputEvent(),
	m_mouseInput(),
	m_beforeMouseInput()
{
}

Input& Input::GetInstance()
{
	static Input instance;
	return instance;
}

void Input::Init()
{
	// インスタンス確保
	m_padInput = std::make_shared<DINPUT_JOYSTATE>();
	m_beforePadInput = std::make_shared<DINPUT_JOYSTATE>();

	// 入力チェック方法を設定する
	// ここは結局決め打ちなのね
	m_checkFunctinMap["Keyboard"] =
		[&](const int code)
		{
			// キーボードのやり方で入力を取得
			return m_keyInput[code];
		};
	m_checkFunctinMap["PadButton"] =
		[&](const int code)
		{
			// パッド
			return m_padInput->Buttons[code];
		};
	m_checkFunctinMap["PadPOV"] =
		[&](const int code)
		{
			// 斜め入力も含めたチェック
			return m_padInput->POV[0] == code
				|| m_padInput->POV[0] == code - 4500
				|| m_padInput->POV[0] == code + 4500;
		};
	m_checkFunctinMap["PadTrigger"] =
		[&](const int code)
		{
			// アナログ値を持つトリガーの入力
			if (code == InputID::kPadRT)
			{
				// 右トリガーの入力
				return m_padInput->Z < -kPadTriggerThreshold;
			}
			else
			{
				// 左
				return m_padInput->Z > kPadTriggerThreshold;
			}
		};
	m_checkFunctinMap["Mouse"] =
		[&](const int code)
		{
			// マウス
			return m_mouseInput & code;
		};
	
	// 文字列→Code
	// 外部化のためには必要なのだ
	m_inputCodeMap["KeyReturn"] = KEY_INPUT_RETURN;
	m_inputCodeMap["KeyEsc"] = KEY_INPUT_ESCAPE;
	m_inputCodeMap["KeyLShift"] = KEY_INPUT_LSHIFT;
	m_inputCodeMap["KeyPGUP"] = KEY_INPUT_PGUP;
	m_inputCodeMap["KeyPGDN"] = KEY_INPUT_PGDN;
	m_inputCodeMap["KeySpace"] = KEY_INPUT_SPACE;
	m_inputCodeMap["KeyTab"] = KEY_INPUT_TAB;
	m_inputCodeMap["KeyF2"] = KEY_INPUT_F2;
	m_inputCodeMap["KeyEnd"] = KEY_INPUT_END;
	m_inputCodeMap["KeyAt"] = KEY_INPUT_AT;
	m_inputCodeMap["KeyA"] = KEY_INPUT_A;
	m_inputCodeMap["KeyB"] = KEY_INPUT_B;
	m_inputCodeMap["KeyC"] = KEY_INPUT_C;
	m_inputCodeMap["KeyD"] = KEY_INPUT_D;
	m_inputCodeMap["KeyE"] = KEY_INPUT_E;
	m_inputCodeMap["KeyF"] = KEY_INPUT_F;
	m_inputCodeMap["KeyG"] = KEY_INPUT_G;
	m_inputCodeMap["KeyH"] = KEY_INPUT_H;
	m_inputCodeMap["KeyI"] = KEY_INPUT_I;
	m_inputCodeMap["KeyJ"] = KEY_INPUT_J;
	m_inputCodeMap["KeyK"] = KEY_INPUT_K;
	m_inputCodeMap["KeyL"] = KEY_INPUT_L;
	m_inputCodeMap["KeyM"] = KEY_INPUT_M;
	m_inputCodeMap["KeyN"] = KEY_INPUT_N;
	m_inputCodeMap["KeyO"] = KEY_INPUT_O;
	m_inputCodeMap["KeyP"] = KEY_INPUT_P;
	m_inputCodeMap["KeyQ"] = KEY_INPUT_Q;
	m_inputCodeMap["KeyR"] = KEY_INPUT_R;
	m_inputCodeMap["KeyS"] = KEY_INPUT_S;
	m_inputCodeMap["KeyT"] = KEY_INPUT_T;
	m_inputCodeMap["KeyU"] = KEY_INPUT_U;
	m_inputCodeMap["KeyV"] = KEY_INPUT_V;
	m_inputCodeMap["KeyW"] = KEY_INPUT_W;
	m_inputCodeMap["KeyX"] = KEY_INPUT_X;
	m_inputCodeMap["KeyY"] = KEY_INPUT_Y;
	m_inputCodeMap["KeyZ"] = KEY_INPUT_Z;
	m_inputCodeMap["KeyUp"] = KEY_INPUT_UP;
	m_inputCodeMap["KeyDown"] = KEY_INPUT_DOWN;
	m_inputCodeMap["KeyLeft"] = KEY_INPUT_LEFT;
	m_inputCodeMap["KeyRight"] = KEY_INPUT_RIGHT;
	m_inputCodeMap["KeySpace"] = KEY_INPUT_SPACE;
	m_inputCodeMap["MouseLeft"] = MOUSE_INPUT_LEFT;
	m_inputCodeMap["MouseRight"] = MOUSE_INPUT_RIGHT;
	m_inputCodeMap["MouseMiddle"] = MOUSE_INPUT_MIDDLE;
	m_inputCodeMap["PadA"] = InputID::kPadA;
	m_inputCodeMap["PadB"] = InputID::kPadB;
	m_inputCodeMap["PadX"] = InputID::kPadX;
	m_inputCodeMap["PadY"] = InputID::kPadY;
	m_inputCodeMap["PadL"] = InputID::kPadL;
	m_inputCodeMap["PadR"] = InputID::kPadR;
	m_inputCodeMap["PadSelect"] = InputID::kPadSelect;
	m_inputCodeMap["PadStart"] = InputID::kPadStart;
	m_inputCodeMap["LStick"] = InputID::kPadLStick;
	m_inputCodeMap["LRtick"] = InputID::kPadRStick;
	m_inputCodeMap["PadPOVUp"] = InputID::kPadPOVUp;
	m_inputCodeMap["PadPOVUpRight"] = InputID::kPadPOVUpRight;
	m_inputCodeMap["PadPOVRight"] = InputID::kPadPOVRight;
	m_inputCodeMap["PadPOVDownRight"] = InputID::kPadPOVDownRight;
	m_inputCodeMap["PadPOVDown"] = InputID::kPadPOVDown;
	m_inputCodeMap["PadPOVDownLeft"] = InputID::kPadPOVDownLeft;
	m_inputCodeMap["PadPOVLeft"] = InputID::kPadPOVLeft;
	m_inputCodeMap["PadPOVUpLeft"] = InputID::kPadPOVUpLeft;
	m_inputCodeMap["PadRT"] = InputID::kPadRT;
	m_inputCodeMap["PadLT"] = InputID::kPadLT;

	// 入力イベント
	LoadInputEvents(kEventFilePath);
}

void Input::Update()
{
	// 前のフレームの入力を記憶
	// shared_ptrを何も考えずに代入したら参照先を共有してしまった
	// なのでswapで対応
	// でもなんか効率よさそうでかっこいい
	std::swap(m_padInput, m_beforePadInput);
	int padInputResult = GetJoypadDirectInputState(DX_INPUT_PAD1, m_padInput.get());
	// キー
	m_beforeKeyInput = m_keyInput;
	GetHitKeyStateAll(m_keyInput.data());

	// 左スティックをキーボードで代替する入力を取得
	int lKeyX = 0, lKeyY = 0;
	if (IsPressed("LStickUp"))    lKeyY -= 1000;
	if (IsPressed("LStickDown"))  lKeyY += 1000;
	if (IsPressed("LStickRight")) lKeyX += 1000;
	if (IsPressed("LStickLeft"))  lKeyX -= 1000;

	int leftX = m_padInput->X, leftY = m_padInput->Y;
	if (leftX == 0) leftX = lKeyX;
	if (leftY == 0) leftY = lKeyY;

	// 右スティックをキーボードで代替する入力を取得
	int rKeyX = 0, rKeyY = 0;
	if (IsPressed("CameraUp"))	  rKeyY -= 1000;
	if (IsPressed("CameraDown"))  rKeyY += 1000;
	if (IsPressed("CameraRight")) rKeyX += 1000;
	if (IsPressed("CameraLeft"))  rKeyX -= 1000;

	int rightX = m_padInput->Rx, rightY = m_padInput->Ry;
	if (rightX == 0)	rightX = rKeyX;
	if (rightY == 0)	rightY = rKeyY;

	// アナログ入力の大きさを -1～1に変換する
	Vector2 rightInputAxis(static_cast<float>(rightX), static_cast<float>(rightY));
	rightInputAxis /= 1000;
	// 大きさが1以上にならないようにする
	if (rightInputAxis.SqrMagnitude() > 1.0f)
	{
		rightInputAxis.Normalize();
	}
	Vector2 leftInputAxis(static_cast<float>(leftX), static_cast<float>(leftY));
	leftInputAxis /= 1000;
	// 大きさが1以上にならないようにする
	if (leftInputAxis.SqrMagnitude() > 1.0f)
	{
		leftInputAxis.Normalize();
	}

	// ここで前フレームの入力を覚えておく
	m_beforeLeftInputAxis = m_leftInputAxis;
	m_beforeRightInputAxis = m_rightInputAxis;
	// そして更新
	m_leftInputAxis = leftInputAxis;
	m_rightInputAxis = rightInputAxis;


	// マウスの入力を覚えておく
	m_beforeMouseInput = m_mouseInput;
	m_mouseInput = GetMouseInput();

	// 入力チェック
	CheckInput();
}

void Input::Draw()
{
	for (int i = 0; auto& button : m_padInput->Buttons)
	{
		if (button)
		{
			DrawFormatString(0,50 + 15 * i, 0xffffff, "InputButton:%d = true\n", i);
		}
		else
		{
			DrawFormatString(0,50 + 15 * i, 0xffffff, "InputButton:%d = false\n", i);
		}
		++i;
	}
}

bool Input::IsPressed(const std::string& key) const
{
	// キーチェック
	if (!CheckEventIsValid(key)) return false;

	// timerが0より大きかったらtrue
	return m_pressTimer.at(key);
}

bool Input::IsTrigger(const std::string& key) const
{
	// キーチェック
	if (!CheckEventIsValid(key)) return false;

	// timerが1ならtrue
	return m_pressTimer.at(key) == 1;
}

bool Input::IsReleased(const std::string& key) const
{
	// キーチェック
	if (!CheckEventIsValid(key)) return false;

	// 前のフレームで押されていて、今押されていないときtrue
	return !m_pressTimer.at(key) && m_beforePress.at(key);
}

bool Input::IsHoldPress(const std::string& key, const int frame) const
{
	// キーチェック
	if (!CheckEventIsValid(key)) return false;

	return frame <= m_pressTimer.at(key);
}

bool Input::IsHoldTrigger(const std::string& key, const int frame) const
{
	// キーチェック
	if (!CheckEventIsValid(key)) return false;

	return m_pressTimer.at(key) == frame;
}

bool Input::IsHoldRelease(const std::string& key, const int frame) const
{
	if (!CheckEventIsValid(key)) return false;

	// 今押されていなくて、前のフレームでfarme以上押されていたらtrue
	return !m_pressTimer.at(key) && frame <= m_beforePress.at(key);
}

bool Input::IsPressAny() const
{
	bool result = false;
	// pressTimer見て何らかのイベントが押されてたらtrueを返す
	for (const auto& isPress : m_pressTimer)
	{
		result |= static_cast<bool>(isPress.second);
	}
	return result;
}

const Vector2& Input::GetLeftInputAxis() const
{
	return m_leftInputAxis;
}

const Vector2& Input::GetBeforeLeftInputAxis() const
{
	return m_beforeLeftInputAxis;
}

const Vector2& Input::GetRightInputAxis() const
{
	return m_rightInputAxis;
}

const Vector2& Input::GetBeforeRightInputAxis() const
{
	return m_beforeRightInputAxis;
}

const Vector2 Input::GetMousePos() const
{
	int x, y;
	GetMousePoint(&x, &y);
	return Vector2(static_cast<float>(x), static_cast<float>(y));
}

const Vector2 Input::GetLeftInputAxisIncludePOV() const
{
	Vector2 result = GetLeftInputAxis();
	if (m_padInput->POV[0] == InputID::kPadPOVUp) result.y = std::min(result.y - 1.0f, -1.0f);
	if (m_padInput->POV[0] == InputID::kPadPOVDown) result.y = std::max(result.y + 1.0f, 1.0f);
	if (m_padInput->POV[0] == InputID::kPadPOVUpRight)
	{
		result.y = std::min(result.y - 1.0f, -1.0f);
		result.x = std::max(result.x + 1.0f, 1.0f);
	}
	if (m_padInput->POV[0] == InputID::kPadPOVUpLeft)
	{
		result.y = std::min(result.y - 1.0f, -1.0f);
		result.x = std::min(result.x - 1.0f, -1.0f);
	}
	if (m_padInput->POV[0] == InputID::kPadPOVDownRight)
	{
		result.y = std::max(result.y + 1.0f, 1.0f);
		result.x = std::max(result.x + 1.0f, 1.0f);
	}
	if (m_padInput->POV[0] == InputID::kPadPOVDownLeft)
	{
		result.y = std::max(result.y + 1.0f, 1.0f);
		result.x = std::min(result.x - 1.0f, -1.0f);
	}
	if (m_padInput->POV[0] == InputID::kPadPOVLeft) result.x = std::min(result.x - 1.0f, -1.0f);
	if (m_padInput->POV[0] == InputID::kPadPOVRight) result.x = std::max(result.x + 1.0f, 1.0f);
	return result;
}

const Vector2 Input::GetBeforeLeftInputAxisIncludePOV() const
{
	Vector2 result = GetBeforeLeftInputAxis();
	if (m_beforePadInput->POV[0] == InputID::kPadPOVUp) result.y = std::min(result.y - 1.0f, -1.0f);
	if (m_beforePadInput->POV[0] == InputID::kPadPOVDown) result.y = std::max(result.y + 1.0f, 1.0f);
	if (m_beforePadInput->POV[0] == InputID::kPadPOVUpRight)
	{
		result.y = std::min(result.y - 1.0f, -1.0f);
		result.x = std::max(result.x + 1.0f, 1.0f);
	}
	if (m_beforePadInput->POV[0] == InputID::kPadPOVUpLeft)
	{
		result.y = std::min(result.y - 1.0f, -1.0f);
		result.x = std::min(result.x - 1.0f, -1.0f);
	}
	if (m_beforePadInput->POV[0] == InputID::kPadPOVDownRight)
	{
		result.y = std::max(result.y + 1.0f, 1.0f);
		result.x = std::max(result.x + 1.0f, 1.0f);
	}
	if (m_beforePadInput->POV[0] == InputID::kPadPOVDownLeft)
	{
		result.y = std::max(result.y + 1.0f, 1.0f);
		result.x = std::min(result.x - 1.0f, -1.0f);
	}
	if (m_beforePadInput->POV[0] == InputID::kPadPOVLeft) result.x = std::min(result.x - 1.0f, -1.0f);
	if (m_beforePadInput->POV[0] == InputID::kPadPOVRight) result.x = std::max(result.x + 1.0f, 1.0f);
	return result;
}

void Input::AddEvent(const std::string& key, const InputDevice& device)
{
	// 重複回避は消えました
	// 等価演算子が作れなくて消えました

	m_inputEvent[key].emplace_back(device);
	// キーを作る
	m_pressTimer[key] = 0;
}

void Input::LoadInputEvents(const std::string& loadPath)
{
	// CSV読み込み
	auto loader = CSVLoader();
	auto baseData = loader.LoadCSV(loadPath, kHeader);

	assert(baseData.ColumnSize() == kColumnSize && "要素数が合ってない");

	for (auto& datas : baseData.data)
	{
		// CSVは偶に嘘をつきますから
		assert(m_checkFunctinMap.contains(datas[1]) && "不明なデバイスタイプです");
		assert(m_inputCodeMap.contains(datas[2]) && "対応する入力コードが見つからなかった");

		// キーに対応するデバイス関数と入力コードをぶち込む
		AddEvent(datas[0], InputDevice(m_checkFunctinMap[datas[1]], m_inputCodeMap[datas[2]]));
	}
}

void Input::CheckInput()
{
	// 前のフレームの入力を覚えておく
	m_beforePress = m_pressTimer;

	// 全イベントに対して入力チェック
	for (const auto& pair : m_inputEvent)
	{
		// 一つのイベントキーに対する全デバイスの全入力
		auto& inputEvents = pair.second;

		bool isPressed = false;
		for (const auto& event : inputEvents)
		{
			// デバイスに対応したチェック処理を実行
			isPressed |= event.CheckIsInput();
		}
		// 得られた結果をmapへ
		if (isPressed)
		{
			// 押してるフレームに加算
			m_pressTimer[pair.first] += 1;
		}
		else
		{
			// タイマーを0に
			m_pressTimer[pair.first] = 0;
		}
	}
}

bool Input::CheckEventIsValid(const std::string& key) const
{
	if (!m_pressTimer.contains(key))
	{
		assert(false && "キーが存在しなかった");
		return false;
	}

	return true;
}