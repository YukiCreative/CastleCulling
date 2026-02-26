#pragma once

// スクリーン全体にかける画像効果の基底クラス
class PostEffect abstract
{
public:

	virtual ~PostEffect() = default;

	// PSや定数バッファの読み込みをする時間
	virtual void Init() abstract;
	// 定数バッファの更新をする時間
	virtual void Update() abstract;
	virtual void Draw(const int rt) const abstract;
	
protected:

	// これだけは共通しているからこっちに書いている
	int m_psH = -1;

private:

	// テクスチャなどは派生先によって数が変わってくるので基底で実装できない

};

