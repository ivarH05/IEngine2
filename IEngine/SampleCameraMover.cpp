#include "SampleCameraMover.h"

void SampleCameraMover::Update()
{
	Vector2 mousePosition = Input::GetMousePosition();
	Vector2 mouseDelta = mousePosition - _lastMousePosition;
	_lastMousePosition = mousePosition;

	if (Input::GetMouseButton(1))
	{
		Vector3 mouseEuler = Vector3(mouseDelta.y, -mouseDelta.x, 0.0f) * _sensitivity;
		transform->SetEulerAngles(transform->GetEulerAngles() + mouseEuler);
	}

	Vector3 movementInput = GetMovementInput();

	Vector3 forward = transform->Forwards();
	forward.y = 0.0f;
	forward = forward.Normalized();
	Vector3 right = transform->Right();
	right.y = 0.0f;
	right = right.Normalized();
	Vector3 movement = (forward * movementInput.z + right * movementInput.x + Vector3::Up() * movementInput.y) * Time::GetDeltaTime() * 5.0f;
	transform->SetPosition(transform->GetPosition() + movement);
}

Vector3 SampleCameraMover::GetMovementInput()
{
	Vector3 movementInput = Vector3::Zero();
	if (Input::GetKey(KeyCode::W))
		movementInput.z += 1.0f;
	if (Input::GetKey(KeyCode::S))
		movementInput.z -= 1.0f;
	if (Input::GetKey(KeyCode::Q))
		movementInput.y -= 1.0f;
	if (Input::GetKey(KeyCode::E))
		movementInput.y += 1.0f;
	if (Input::GetKey(KeyCode::A))
		movementInput.x -= 1.0f;
	if (Input::GetKey(KeyCode::D))
		movementInput.x += 1.0f;
	return movementInput;
}