#include "Time.h"
#include <GLFW/glfw3.h>
#include <cmath>

namespace
{
	double _previousTime = 0.0;
	float _time = 0.0f;
	float _unscaledTime = 0.0f;
	float _deltaTime = 0.0f;
	float _unscaledDeltaTime = 0.0f;
	float _timeScale = 1.0f;
	float _fixedDeltaTime = 0.02f;
	bool _hasPreviousTime = false;
}

void Time::Tick()
{
	const double currentTime = glfwGetTime();
	if (!_hasPreviousTime)
	{
		_previousTime = currentTime;
		_hasPreviousTime = true;
		return;
	}

	const double elapsedTime = currentTime - _previousTime;
	_previousTime = currentTime;
	_unscaledDeltaTime = static_cast<float>(elapsedTime > 0.0 ? elapsedTime : 0.0);
	_deltaTime = _unscaledDeltaTime * _timeScale;
	_unscaledTime += _unscaledDeltaTime;
	_time += _deltaTime;
}

float Time::GetTime()
{
	return _time;
}

float Time::GetUnscaledTime()
{
	return _unscaledTime;
}

float Time::GetDeltaTime()
{
	return _deltaTime;
}

float Time::GetUnscaledDeltaTime()
{
	return _unscaledDeltaTime;
}

float Time::GetTimeScale()
{
	return _timeScale;
}

void Time::SetTimeScale(float timeScale)
{
	if (std::isfinite(timeScale) && timeScale >= 0.0f)
		_timeScale = timeScale;
}

float Time::GetTimeStep()
{
	return _fixedDeltaTime;
}

void Time::SetTimeStep(float fixedDeltaTime)
{
	if (std::isfinite(fixedDeltaTime) && fixedDeltaTime > 0.0f)
		_fixedDeltaTime = fixedDeltaTime;
}

float Time::GetFixedDeltaTime()
{
	return _fixedDeltaTime;
}
