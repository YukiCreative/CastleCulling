#pragma once

class Application
{
public:
	static Application& GetInstance();

	bool Init();
	void Run();
	// mainの最後に実行される関数
	void Tarminate() const;

	// ゲームを終了させるときはこっち
	void QuitGame();

	int GetRT() const { return m_rt; }

private:
	Application();
	Application(const Application&) = delete;
	void operator=(const Application&) = delete;

	// trueなら実行スキップ
	// falseで通す
	bool DebugPause();

private:

	// ウィンドウモードかどうか
	bool m_isWindowMode = false;

	bool m_isRunning;
	bool m_isPause;

	// 仮
	// 描画結果を1フレームの間保持しておく
	int m_rt = -1;
};

