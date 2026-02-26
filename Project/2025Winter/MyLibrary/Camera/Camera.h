#pragma once
#include "../Utility/RangeLimitedValue.h"
#include "../Geometry/Vector3.h"
#include "../Geometry/Vector2.h"
#include <memory>
#include <list>

class Player;
class CameraController;

namespace DxLib
{
	struct tagMATRIX;
}


class Camera
{
	friend CameraController;
public:
	Camera();
	~Camera();

	void Init();
	// 最初に座標データを入れるvar
	// イージングが発生しない
	void Init(const Vector3& targetPos, const Vector3& targetDir, const float cameraDistance);
	void Update();
	void Draw_Debug() const;

	// 注視点
	void SetTargetPos(const Vector3& targetPos);
	// Y軸基準でtargetPosを中心に回転
	// 回転速度を反映
	void RotateCameraH(const float rad);
	// カメラを上下に回転させる
	// 回転速度を反映
	void RotateCameraV(const float rad);
	// カメラの向きを直接設定する
	// 注視点→カメラ
	void SetCameraDir(const Vector3& dir);
	// targetPos→posの向きを設定
	void SetTargetDir(const Vector3& dir);
	// pos→targetPosの単位ベクトル
	Vector3 GetCameraDir() const;
	// XZ平面に限ったカメラの向きを取得
	Vector3 GetCameraDirXZ() const;
	// 与えられたベクトルをカメラのXZ平面の向きに回転させる
	// 第二引数に入れられた座標軸をカメラの奥行として設定する
	// 例：vec2={0,0,1} → z+方向がカメラの奥行になる
	Vector3 RotateVecToCameraDirXZ(const Vector3& vec, const Vector3& vec2);
	void SetTargetFoV(const float deg);
	// イージング要らないときあるよね
	void SetFoVImmediately(const float deg);
	// 注視点からある向きにどれだけの距離離れているか設定
	void SetTargetDistance(const float dist);
	float GetTargetDistance() const;
	float GetTargetDistanceXZ() const;
	Vector3 GetTargetPos() const { return m_targetPos; }
	float GetCameraNearFarLength() const;
	// カメラ距離をリセット
	void SetCameraDistanceDefault();
	// カメラを振動
	void SetShake(const int frame, const int strength);
	// カメラ距離に倍率を掛けられる
	void SetDistanceOffset(const float offset) { m_distOffset = offset; }
	// 今のlerpしてる座標を返す
	Vector3 GetPos() const { return m_lerpedTargetPos + m_targetToCamera * m_lerpedTargetDistance + m_shakePos; }

	// このカメラのパラメータをDxLibのカメラに反映する
	void Commit();
	
	// startからendへratio進んだ結果を自分に代入します
	void Easing(std::shared_ptr<Camera> start, std::shared_ptr<Camera> end, RangeLimitedValue<float, 0.0f, 1.0f> ratio);
	// パラメータのコピーを行う
	void CopyParam(std::shared_ptr<Camera> copiedCamera);

private:
	// どこに向くか
	Vector3 m_targetPos;
	// 実際に見る位置
	Vector3 m_lerpedTargetPos;
	// 注視点から見たカメラの向き
	Vector3 m_targetToCamera;
	// 注視点とカメラの距離
	float m_targetDistance;
	float m_lerpedTargetDistance;
	// 視野角を滑らかに変化させたい
	float m_lerpedFoV;
	float m_targetFoV;
	// カメラの水平、垂直の回転速度
	Vector2 m_cameraVel;
	// カメラの距離の補正
	// 当たり判定を考慮するときに使う
	float m_distOffset = 1.0f;

	// カメラの振動分
	Vector3 m_shakePos;
	int m_shakeFrame;
	int m_startFrame;
	int m_shakeStrength;

private:
	void Rotate();
	void SetShakePos();
};