#pragma once
#include "../Geometry/Vector3.h"

namespace DxLib
{
	struct tagMATRIX;
}

// エフェクトクラス
class EffekseerEffect
{
public:
	EffekseerEffect();
	~EffekseerEffect();

	void Init(const int handle, const Vector3& initPos);
	
	// 位置設定
	void SetPos   (const Vector3& pos);
	// オイラー角で回転
	void SetRotate(const Vector3& rad);
	// 回転軸と回転角度を設定
	void SetRotate(const Vector3& axis, const float angle);
	// 位置、拡大率、回転をすべてこの行列に入れてください
	void SetRotate(const DxLib::tagMATRIX& mat);
	// 拡縮
	void SetScale (const Vector3& scale);
	// 再生速度
	void SetPlaySpeed(const float speed);
	// 動的パラメータを設定する
	void SetDynamicParam(const float x, const float y, const float z, const float w);
	// 一つのパラメータだけいじりたいときに
	void SetDynamicParamX(const float x);
	void SetDynamicParamY(const float y);
	void SetDynamicParamZ(const float z);
	void SetDynamicParamW(const float w);
	// 色
	void SetColor(const int r, const int g, const int b, const int a);
	// トリガーを送る
	// トリガーは0～3の4つ
	// それ以上を送っても何にもなりません
	void SendTrigger(const int triggerNum);

	const int  GetHandle() const { return m_handle; }
	const bool IsPlaying() const;
	// このエフェクトを削除
	void Kill();

	// 子のエフェクトが特別にTimeScaleの影響を受けない時にtrueにする
	void SetIsAffectedTimeScale(const bool is);
	bool IsAffectedTimeScale()const { return m_isAffectedTimeScale; }

protected:
	int m_handle;
	bool m_isAffectedTimeScale = true;
};

