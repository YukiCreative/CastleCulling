#pragma once

// どこからでも見えるのでコードが汚くなりそうなら改善する

// ゲームの進行状況を見たい
namespace GameStatus
{
	enum class Statement
	{
		kInGame,  // ステージ攻略中
		kCleared, // クリアした
		kOutGame,
	};

	// ゲームの状態
	// constなし参照で返すので代入もできます
	// 生のグローバル変数がよくないのでこのような実装になっている
	Statement& GetGameState();
}