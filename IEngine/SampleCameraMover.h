#pragma once
#include "MonoBehaviour.h"
#include "Input.h"
#include "Time.h"

using namespace IEngine;

class SampleCameraMover :
	public MonoBehaviour<SampleCameraMover>
{
private:
	Vector2 _lastMousePosition;
	float _sensitivity = 0.1f;

	Vector3 GetMovementInput();

public:
	void Update();
};