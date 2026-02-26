#pragma once
#include <list>
#include <memory>
#include "MyLibrary/Utility/RangeLimitedValue.h" 

class Camera;

// カメラを制御
class CameraController
{
private:
	CameraController();
	CameraController(const CameraController&) = delete;
	void operator=(const CameraController&) = delete;

public:
	~CameraController()
	{

	}

	static CameraController& GetInstance();

	void Update();

	// シーンから新しいカメラを追加したり
	// イベントシーンのために一時的にカメラの挙動を変えたり
	void AddCamera(std::shared_ptr<Camera> addCamera);
	// アクティブなカメラを指定されたカメラと入れ変える
	void ChangeCamera(std::shared_ptr<Camera> changeCamera);
	// 今のカメラを取り除く
	// 今のところカメラ0個を許容する
	void RemoveCamera();
	// アクティブなカメラのパラメータをDxライブラリのカメラに適用
	//  レンダーターゲットを切り替えてカメラが初期化されたときとかに使う
	void SetCameraParam();
	// 今有効になっている(配列の一番上にある)カメラを返します
	// なんもないときはなんも返しません
	std::shared_ptr<Camera> GetCurrentCamera() const;

	// 入れられたカメラとcurrentカメラでのイージングを行う
	// アクティブカメラはイージング用に新しくなる
	void EasingCamera(std::shared_ptr<Camera> easeTarget, const float easeSpeed);
	// イージングを終了
	void EndEase();

private:

	// back()のカメラをアクティブカメラとして扱う
	std::list<std::shared_ptr<Camera>> m_cameraList;

	std::shared_ptr<Camera> m_easingStart;
	std::shared_ptr<Camera> m_easingTarget;

	// カメライージング
	RangeLimitedValue<float, 0.0f, 1.0f> m_easingRatio;
	float m_easeSpeed = 0.016f;

	// 関数ポインタ
	using UpdateState = void (CameraController::*)();

	UpdateState m_updateState;

	void NormalUpdate();
	void EasingUpdate();
};

