#pragma once
#include "Vector4.h"
#include "Vector3.h"

namespace IEngine
{
	struct Color
	{
	public:
		float r, g, b, a = 0;

		Color() : r(0), g(0), b(0), a(1) {}

		Color(float r, float g, float b, float a) : r(r), g(g), b(b), a(a) {}

		Color(float r, float g, float b) : r(r), g(g), b(b), a(1) {}

		Color(const Vector3 vec) : r(vec.x), g(vec.y), b(vec.z), a(1) {}

		Color(const Vector4 vec) : r(vec.x), g(vec.y), b(vec.z), a(vec.w) {}

		static Color Black()
		{
			return Color(0, 0, 0, 1);
		}

		static Color White()
		{
			return Color(1, 1, 1, 1);
		}
	};
}