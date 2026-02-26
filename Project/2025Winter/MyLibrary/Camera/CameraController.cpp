#include "CameraController.h"
#include "Camera.h"

CameraController::CameraController() :
	m_updateState(&CameraController::NormalUpdate)
{
}

CameraController& CameraController::GetInstance()
{
	static CameraController instance;
	return instance;
}

void CameraController::Update()
{
	(this->*m_updateState)();
}

void CameraController::AddCamera(std::shared_ptr<Camera> addCamera)
{
	m_cameraList.emplace_back(addCamera);
}

void CameraController::ChangeCamera(std::shared_ptr<Camera> changeCamera)
{
	if (!m_cameraList.empty())
	{
		m_cameraList.pop_back();
	}

	m_cameraList.emplace_back(changeCamera);
}

void CameraController::RemoveCamera()
{
	if (m_cameraList.empty()) return;

	m_cameraList.pop_back();
}

void CameraController::SetCameraParam()
{
	m_cameraList.back()->Commit();
}

std::shared_ptr<Camera> CameraController::GetCurrentCamera() const
{
	if (m_cameraList.empty()) return nullptr;

	return m_cameraList.back();
}

void CameraController::EasingCamera(std::shared_ptr<Camera> easeTarget, const float easeSpeed)
{
	m_easeSpeed = easeSpeed;

	// 今のカメラをイージング開始時として別に移す
	m_easingStart = m_cameraList.back();
	m_cameraList.pop_back();
	m_easingTarget = easeTarget;

	auto newCamera = std::make_shared<Camera>();
	newCamera->Init();

	m_cameraList.emplace_back(newCamera);

	m_updateState = &CameraController::EasingUpdate;
}

void CameraController::EndEase()
{
	// 元の処理に戻す
	m_updateState = &CameraController::NormalUpdate;

	m_easingStart.reset();
	m_easingTarget.reset();
	m_easingRatio.SetMin();
}

void CameraController::NormalUpdate()
{
	if (m_cameraList.empty()) return;

	// いつもの処理
	// アクティブなカメラをいじる
	m_cameraList.back()->Update();
}

void CameraController::EasingUpdate()
{
	if (m_cameraList.empty()) return;

	// 割合進めて
	m_easingRatio += m_easeSpeed;

	// 反映して
	m_cameraList.back()->Easing(m_easingStart, m_easingTarget, m_easingRatio.Value());

	// DXLibのカメラに反映
	m_cameraList.back()->Commit();

	// イージングが終わったら
	if (m_easingRatio.IsMax())
	{
		EndEase();
	}
}