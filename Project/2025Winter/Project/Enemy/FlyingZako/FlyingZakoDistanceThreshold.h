#pragma once

// 移動の定数を一か所にまとめたかった
namespace FlyingZakoDistanceThreshold
{
	// プレイヤーからこれだけ離れたら前進
	constexpr float kFowardThreshold = 1000000.0f;

	// 前進移動をやめる距離
	constexpr float kStopFowardThreshold = 800000.0f;

	// この間にとどまる

	// 後退をやめる距離
	constexpr float kStopBackThreshold = 500000.0f;

	// プレイヤーにこれだけ近づいたら後退
	constexpr float kBackThreshold = 300000.0f;
}