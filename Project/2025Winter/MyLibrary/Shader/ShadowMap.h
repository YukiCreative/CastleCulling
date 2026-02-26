#pragma once
#include "../Geometry/Vector3.h"

//DxLibの影機能を使いやすくしたい
class ShadowMap
{
private:
	ShadowMap();
	ShadowMap(const ShadowMap&) = delete;
	void operator=(const ShadowMap&) = delete;

public:
	~ShadowMap();

	static ShadowMap& GetInstance();

	// テクスチャサイズは2の乗数である必要がある
	void Init(const Vector3& areaMin, const Vector3& areaMax, const int textureSize, const Vector3& lightDir);

	// 描画先を影に
	void StartShadowMapDraw() const;

	// この間にDrawをすると影のほうに送られる

	// 影情報追加終了
	void EndShadowMapDraw() const;

	// ここで通常通りのモデルの描画

	// 追加した影の影響を受けなくする
	void UnsetShadowMap() const;

	// この後は再びStartするまで影なしの描画
	
	// 影描画が有効な箱の中心位置を設定する
	// プレイヤーに追従して周りだけ影処理するのが主
	void SetShadowMapAreaPos(const Vector3& pos);

	// 影をシミュレーションする際の光の方向を設定する
	// Directionalライトしか現状使えません(DxLibが)
	void SetLightDir(const Vector3& dir);

private:

	int m_handle = -1;
	Vector3 m_areaMin{};
	Vector3 m_areaMax{};
	Vector3 m_pos{};
	Vector3 m_lightDir{};
};

