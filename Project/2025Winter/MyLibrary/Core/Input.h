#pragma once
#include "../Geometry/Vector2.h"
#include <array>
#include <vector>
#include <string>
#include <unordered_map>
#include <memory>
#include <functional>

namespace InputID
{
	// GetJoyPadDirectInputのキーの対応表です
	constexpr int kPadA = 0;
	constexpr int kPadB = 1;
	constexpr int kPadX = 2;
	constexpr int kPadY = 3;
	constexpr int kPadL = 4;
	constexpr int kPadR = 5;
	constexpr int kPadSelect = 6;
	constexpr int kPadStart = 7;
	constexpr int kPadLStick = 8;
	constexpr int kPadRStick = 9;
	constexpr int kPadPOVUp = 0;
	constexpr int kPadPOVUpRight = 4500;
	constexpr int kPadPOVRight = 9000;
	constexpr int kPadPOVDownRight = 13500;
	constexpr int kPadPOVDown = 18000;
	constexpr int kPadPOVDownLeft = 22500;
	constexpr int kPadPOVLeft = 27000;
	constexpr int kPadPOVUpLeft = 31500;

	// コントローラートリガー定数

	// 私が決めた 今決めた
	constexpr int kPadRT = 0;
	constexpr int kPadLT = 1;
}

namespace DxLib
{
	struct tagDINPUT_JOYSTATE;
}

enum class DeviceType
{
	kKeyboard,
	kPadButton,
	kPadTrigger,
	kPadPOV,
	kMouse,
};

struct InputDevice
{
	// 何も引数がないやつを削除する
	InputDevice() = delete;

	InputDevice(const std::function<bool(const int)> checkFunction, int code) :
		m_checkFunction(checkFunction),
		m_inputCode(code)
	{
	}

	bool CheckIsInput() const
	{
		return m_checkFunction(m_inputCode);
	}

private:

	std::function<bool(const int)> m_checkFunction;
	int m_inputCode;
};

class Input
{
public:
	static Input& GetInstance();

	void Init();
	void Update();
	void Draw();

	// 押されている
	bool IsPressed(const std::string& key) const;
	// 今まさに押された
	bool IsTrigger(const std::string& key) const;
	// 今まさに離された
	bool IsReleased(const std::string& key) const;
	// frame以上押されている
	bool IsHoldPress(const std::string& key, const int frame) const;
	// 今ちょうどframe長押しされた
	bool IsHoldTrigger(const std::string& key, const int frame) const;
	// frame以上長押しされた後、ボタンが離された
	bool IsHoldRelease(const std::string& key, const int frame) const;

	// 全てのイベントをチェックして何らか押されていたらtrue
	bool IsPressAny() const;

	// アナログコントローラ＆十字キーの入力
	const Vector2& GetLeftInputAxis() const;
	const Vector2& GetBeforeLeftInputAxis() const;
	const Vector2& GetRightInputAxis() const;
	const Vector2& GetBeforeRightInputAxis() const;
	const Vector2 GetMousePos() const;

	// 十字キーを含んだ左スティック入力を返します
	const Vector2 GetLeftInputAxisIncludePOV() const;
	// 位置フレーム前の十字キー含んだスティック入力
	const Vector2 GetBeforeLeftInputAxisIncludePOV() const;

	// keyにdeviceの内容を追加します
	// すでに存在する場合は何もしません
	void AddEvent(const std::string& key,const InputDevice& device);

	// 入力イベントを読み込みます
	// 複数のファイルを読み込むと、その分だけイベントが追加されます
	void LoadInputEvents(const std::string& loadPath);

public:

	// 外部からイベントを追加するためにこれらを参照したい

	// それぞれのデバイスに対応したチェック方法を登録する
	std::unordered_map<std::string, std::function<bool(const int)>> m_checkFunctinMap;
	// DxLibの入力コードと僕がCSVに書く文字列との対応表
	// map最強！
	std::unordered_map<std::string, int> m_inputCodeMap;

private:
	// いつものごとくシングルトン
	Input();
	Input(const Input&) = delete;
	void operator=(const Input&) = delete;

	std::shared_ptr<DxLib::tagDINPUT_JOYSTATE> m_padInput;
	std::shared_ptr<DxLib::tagDINPUT_JOYSTATE> m_beforePadInput;

	std::array<char, 256> m_keyInput;
	std::array<char, 256> m_beforeKeyInput;

	Vector2 m_leftInputAxis;
	Vector2 m_beforeLeftInputAxis;
	Vector2 m_rightInputAxis;
	Vector2 m_beforeRightInputAxis;

	int m_mouseInput;
	int m_beforeMouseInput;

	std::unordered_map<std::string, std::vector<InputDevice>> m_inputEvent;
	// 毎フレーム押されてるかをこれに記録
	// 押されているフレームだけ数字が増えていく
	std::unordered_map<std::string, int> m_pressTimer;
	// 位置フレーム前の入力情報
	std::unordered_map<std::string, int> m_beforePress;

private:

	// 押してるか・押してないかをチェックする
	void CheckInput();

	// イベントのキー存在チェックがたくさん出てきたのでまとめる
	bool CheckEventIsValid(const std::string& key) const;
};

