#pragma once
class Time
{
public:
	static void Tick();

	static float GetTime();
	static float GetUnscaledTime();

	static float GetDeltaTime();
	static float GetUnscaledDeltaTime();
	
	static float GetTimeScale();
	static void SetTimeScale(float timeScale);

	static float GetTimeStep();
	static void SetTimeStep(float fixedDeltaTime);

	static float GetFixedDeltaTime();
};

