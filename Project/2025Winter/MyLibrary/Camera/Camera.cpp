#include "Camera.h"
#include "MyLibrary/Geometry/Geometry.h"
#include "Project/Config/ConfigDataHolder.h"
#include <DxLib.h>
#include <EffekseerForDXLib.h>

namespace
{
	constexpr float kInitCameraNear = 60;
	constexpr float kInitCameraFar = 20000;
	constexpr float kLerpStrength = 0.2f;
	constexpr float kDistanceLerpStrength = 0.8f;
	constexpr float kInitFovDegrees = 70.0f * Geometry::kDegToRad;
	constexpr float kChangeFoVSpeed = 0.1f;
	// 見下ろせる最大角度
	// 0に近いほど垂直、1に近い程水平
	constexpr float kCameraVRotPlusThreshold = 0.1f;
	// 見上げられる最大角度
	// 0に近いほど垂直、1に近い程水平
	constexpr float kCameraVRotMinusThreshold = 0.2f;

	const Vector3 kInitTargetToCamera = Vector3{ 0.0f, 0.0f, 1.0f }.GetNormalize();
	constexpr float kInitCameraDistance = 400.0f;
	constexpr float kCameraDrag = 0.15f;

	// カメラの回転速度の補正
	constexpr float kCameraRotSpeedMult = 0.025f;
}

Camera::Camera() :
	m_targetToCamera(kInitTargetToCamera),
	m_targetDistance(kInitCameraDistance),
	m_lerpedTargetDistance(kInitCameraDistance),
	m_targetFoV(kInitFovDegrees),
	m_lerpedFoV(kInitFovDegrees),
	m_shakeFrame(0),
	m_startFrame(1),
	m_shakeStrength(0),
	m_distOffset(1.0f)
{
}

Camera::~Camera()
{
}

void Camera::Init()
{
	SetCameraNearFar(kInitCameraNear, kInitCameraFar);
	SetupCamera_Perspective(m_targetFoV);
}

void Camera::Init(const Vector3& targetPos, const Vector3& targetDir, const float cameraDistance)
{
	// NearFarは変わらない
	SetCameraNearFar(kInitCameraNear, kInitCameraFar);
	SetupCamera_Perspective(m_targetFoV);

	m_targetPos = targetPos;
	m_lerpedTargetPos = m_targetPos;
	m_targetDistance = cameraDistance;
	m_lerpedTargetDistance = m_targetDistance;
	m_targetToCamera = targetDir;
}

void Camera::Update()
{
	Rotate();
	SetShakePos();

	m_lerpedTargetDistance = std::lerp(m_lerpedTargetDistance, m_targetDistance, kDistanceLerpStrength);

	// 注視点をlerp
	m_lerpedTargetPos.LerpMyself(m_targetPos, kLerpStrength);

	m_lerpedFoV = std::lerp(m_lerpedFoV, m_targetFoV, kChangeFoVSpeed);

	Commit();
}

void Camera::Draw_Debug() const
{
	Vector3 cameraPos = GetCameraPosition();
	DrawFormatString(300, 0, 0xffffff, "カメラの現在位置X:%f,Y:%f,Z:%f", cameraPos.x, cameraPos.y, cameraPos.z);
	DrawFormatString(300, 15, 0xffffff, "カメラの現在回転V:%f,H:%f,T:%f", GetCameraAngleVRotate(), GetCameraAngleHRotate(), GetCameraAngleTRotate());

	// 回転軸を手に入れる
	const MATRIX camMat = MTranspose(GetCameraViewMatrix());
	const Vector3 rightAxis = VTransformSR({ 1,0,0 }, camMat);
	DrawLine3D(m_targetPos + rightAxis,  m_targetPos + rightAxis*200,0xffff00);
	const Vector3 strPos = ConvWorldPosToScreenPos(m_targetPos + rightAxis * 200);
	DrawStringF(strPos.x, strPos.y, "←カメラの垂直回転軸", 0xffffff);
}

void Camera::SetTargetPos(const Vector3& targetPos)
{
	m_targetPos = targetPos;
}

void Camera::RotateCameraH(const float rad)
{
	m_cameraVel.x += rad * ConfigDataHolder::GetInstance().GetCameraRotSpeed() * kCameraRotSpeedMult;
}

void Camera::RotateCameraV(const float rad)
{
	m_cameraVel.y += rad * ConfigDataHolder::GetInstance().GetCameraRotSpeed() * kCameraRotSpeedMult;
}

void Camera::SetCameraDir(const Vector3& dir)
{
	m_targetToCamera = dir.GetNormalize();
}

void Camera::SetTargetDir(const Vector3& dir)
{
	m_targetToCamera = dir;
}

Vector3 Camera::GetCameraDir() const
{
	return (-m_targetToCamera).GetNormalize();
}

Vector3 Camera::GetCameraDirXZ() const
{
	const Vector3 temp = GetCameraDir();
	return {temp.x, 0, temp.z};
}

Vector3 Camera::RotateVecToCameraDirXZ(const Vector3& vec, const Vector3& vec2)
{
	auto cameraDir = GetCameraDirXZ().GetNormalize();
	MATRIX camMat = MGetRotVec2(vec2, cameraDir);
	// MGetRotVec2、真反対では正常に機能しないようなので手を加える
	if (vec2.Dot(cameraDir) < -0.99f)
	{
		// XZ平面に限定しているのでこれでおｋ
		auto axis = Vector3::Up();
		camMat = MGetRotAxis(axis, DX_PI_F);
	}
	return VTransformSR(vec, camMat);
}

void Camera::SetTargetFoV(const float deg)
{
	m_targetFoV = deg * Geometry::kDegToRad;
}

void Camera::SetFoVImmediately(const float deg)
{
	m_targetFoV = deg * Geometry::kDegToRad;
	m_lerpedFoV = m_targetFoV;
}

void Camera::SetTargetDistance(const float dist)
{
	m_targetDistance = dist;
}

float Camera::GetTargetDistance() const
{
	return m_targetDistance;
}

float Camera::GetTargetDistanceXZ() const
{
	// targetPosを通るXZ平面上に投影する

	auto targetToCamera = m_targetToCamera * m_targetDistance;

	return targetToCamera.XZ().Magnitude();
}

float Camera::GetCameraNearFarLength() const
{
	return  GetCameraFar() - GetCameraNear();
}

void Camera::SetCameraDistanceDefault()
{
	m_targetDistance = kInitCameraDistance;
}

void Camera::SetShake(const int frame, const int strength)
{
	m_shakeFrame = frame;
	m_startFrame = frame;
	if (m_startFrame < 1) m_startFrame = 1;
	m_shakeStrength = strength;
}

void Camera::Commit()
{
	// DxLibのカメラに反映
	SetCameraPositionAndTarget_UpVecY(m_lerpedTargetPos + m_targetToCamera * m_lerpedTargetDistance * m_distOffset + m_shakePos
		, m_lerpedTargetPos);

	SetupCamera_Perspective(m_lerpedFoV);

	// Effekseerのカメラと同期？する
	Effekseer_Sync3DSetting();
}

void Camera::Easing(std::shared_ptr<Camera> start, std::shared_ptr<Camera> end, RangeLimitedValue<float, 0.0f, 1.0f> ratio)
{
	m_targetPos = start->m_targetPos.Lerp(end->m_targetPos, ratio.Value());
	m_lerpedTargetPos = m_targetPos;
	m_targetToCamera = start->m_targetToCamera.Lerp(end->m_targetToCamera, ratio.Value());
	m_targetDistance = std::lerp(start->m_targetDistance, end->m_targetDistance, ratio.Value());
	m_lerpedTargetDistance = m_targetDistance;
	m_targetFoV = std::lerp(start->m_targetFoV, end->m_targetFoV, ratio.Value());
	m_lerpedFoV = m_targetFoV;
	m_distOffset = std::lerp(start->m_distOffset, end->m_distOffset, ratio.Value());
}

void Camera::CopyParam(std::shared_ptr<Camera> copiedCamera)
{
	m_targetPos = copiedCamera->m_targetPos;
	m_lerpedTargetPos = m_targetPos;
	m_targetToCamera = copiedCamera->m_targetToCamera;
	m_targetDistance = copiedCamera->m_targetDistance;
	m_lerpedTargetDistance = m_targetDistance;
	m_targetFoV = copiedCamera->m_targetFoV;
	m_lerpedFoV = m_targetFoV;
	m_distOffset = copiedCamera->m_distOffset;
}

void Camera::Rotate()
{
	// カメラ速度減衰
	m_cameraVel -= m_cameraVel * kCameraDrag;

	// 水平回転
	m_targetToCamera = VTransformSR(m_targetToCamera, MGetRotY(m_cameraVel.x));

	// 垂直回転
	// まず回転軸を手に入れる
	const MATRIX camMat = MTranspose(GetCameraViewMatrix());
	// カメラにとってのX軸　を取得している
	const Vector3 rightAxis = { camMat.m[0][0],camMat.m[0][1],camMat.m[0][2] };

	// 一定以上急な角度にならないようにする
	// 回転しようとしている向きが、角度を元に戻す方向なら許す
	const Vector3 unitTargetToCamera = m_targetToCamera.GetNormalize();
	const Vector3 unitTargetToCameraXZ = { unitTargetToCamera.x, 0, unitTargetToCamera.z };
	const float dot = unitTargetToCamera.Dot(unitTargetToCameraXZ);

	if ((dot < kCameraVRotPlusThreshold  && m_cameraVel.y > 0 && m_targetToCamera.y > 0) ||
		(dot < kCameraVRotMinusThreshold && m_cameraVel.y < 0 && m_targetToCamera.y < 0)
		)
	{
		m_cameraVel.y = 0;
		return;
	}

	// 回転軸にそって回転
	m_targetToCamera = VTransform(m_targetToCamera, MGetRotAxis(rightAxis, m_cameraVel.y));
}

void Camera::SetShakePos()
{
	// 時間によって強さを弱める
	const float strength = m_shakeStrength * (static_cast<float>(m_shakeFrame) / static_cast<float>(m_startFrame));
	
	const float x = GetRand(static_cast<int>(strength)) - strength * 0.5f;
	const float y = GetRand(static_cast<int>(strength)) - strength * 0.5f;
	const float z = GetRand(static_cast<int>(strength)) - strength * 0.5f;

	// shakePosをランダムに
	m_shakePos = Vector3(x, y, z);

	--m_shakeFrame;
	if (m_shakeFrame < 0) m_shakeFrame = 0;
}
