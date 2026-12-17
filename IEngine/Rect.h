#pragma once
#include "Vector2.h"

namespace IEngine
{
	class Rect
	{
	public:
		float x, y, width, height;

		Rect();
		Rect(float x, float y, float width, float height);
		Rect(const Vector2& position, const Vector2& size);

		Vector2 GetCenter() const;
		bool Overlaps(const Vector2& point) const;
		bool Overlaps(const Rect& other) const;

		static Rect Zero();
		static Rect MinMaxRect(const Vector2& min, const Vector2& max);

		bool operator==(const Rect& other) const;
		bool operator!=(const Rect& other) const;
	};

}