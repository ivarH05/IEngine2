#include "Camera.h"
#include "Mathf.h"
#include "Transform.h"

namespace IEngine
{
	namespace
	{
		Pointer<Camera> _instance;
	}

	void Camera::Start()
	{
		_instance = this;
	}

	Camera::~Camera()
	{
		if (_instance == this)
			_instance = nullptr;
	}

	float Camera::GetFieldOfView() const
	{
		return _fieldOfView;
	}

	void Camera::SetFieldOfView(float value)
	{
		_fieldOfView = value;
	}

	float Camera::GetNearPlane() const
	{
		return _nearPlane;
	}

	void Camera::SetNearPlane(float value)
	{
		_nearPlane = value;
	}

	float Camera::GetFarPlane() const
	{
		return _farPlane;
	}

	void Camera::SetFarPlane(float value)
	{
		_farPlane = value;
	}

	Matrix4x4 Camera::GetViewMatrix()
	{
		if (_instance == nullptr)
			return Matrix4x4::Identity();

		return _instance->transform->GetMatrix().Inverse();
	}

	Matrix4x4 Camera::GetProjectionMatrix()
	{
		if (_instance == nullptr)
			return Matrix4x4::Identity();

		const float fieldOfView = _instance->GetFieldOfView();
		const float nearPlane = _instance->GetNearPlane();
		const float farPlane = _instance->GetFarPlane();
		const float scale = 1.0f / Mathf::Tan(fieldOfView * Mathf::Deg2Rad * 0.5f);

		constexpr float aspectRatio = 16.0f / 9.0f;

		return Matrix4x4(
			scale / aspectRatio, 0.0f, 0.0f, 0.0f,
			0.0f, scale, 0.0f, 0.0f,
			0.0f, 0.0f, (farPlane + nearPlane) / (nearPlane - farPlane),
				(2.0f * farPlane * nearPlane) / (nearPlane - farPlane),
			0.0f, 0.0f, -1.0f, 0.0f);
	}

	void Camera::GetClipPlanes(float& nearPlane, float& farPlane)
	{
		nearPlane = _instance == nullptr ? 0.01f : _instance->GetNearPlane();
		farPlane = _instance == nullptr ? 1000.0f : _instance->GetFarPlane();
	}

	Vector3 Camera::GetPosition()
	{
		if (_instance == nullptr)
			return Vector3::Zero();

		return _instance->transform->GetPosition();
	}
}
