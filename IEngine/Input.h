#pragma once
#include "KeyCode.h"
#include "Vector2.h"

namespace IEngine
{
	class Input
	{
	public:
		static void Tick();

		static bool GetKey(const KeyCode key);
		static bool GetKeyDown(const KeyCode key);
		static bool GetKeyUp(const KeyCode key);

		static Vector2 GetMousePosition();
		static bool GetMouseButton(const int button);
		static bool GetMouseButtonDown(const int button);
		static bool GetMouseButtonUp(const int button);
	};
}