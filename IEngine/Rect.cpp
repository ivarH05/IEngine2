#include "Rect.h"

namespace IEngine
{
	Rect::Rect()
		: Rect(0.0f, 0.0f, 0.0f, 0.0f)
	{ }

	Rect::Rect(float x, float y, float width, float height)
		: x(x), y(y), width(width), height(height)
	{ }

	Rect::Rect(const Vector2& position, const Vector2& size)
		: Rect(position.x, position.y, size.x, size.y)
	{ }

	Vector2 Rect::GetCenter() const
	{
		return Vector2(x + width * 0.5f, y + height * 0.5f);
	}

	bool Rect::Overlaps(const Vector2& point) const
	{
		return point.x >= x && point.x <= x + width &&
			point.y >= y && point.y <= y + height;
	}

	bool Rect::Overlaps(const Rect& other) const
	{
		return x <= other.x + other.width && x + width >= other.x &&
			y <= other.y + other.height && y + height >= other.y;
	}

	Rect Rect::Zero()
	{
		return Rect();
	}

	Rect Rect::MinMaxRect(const Vector2& min, const Vector2& max)
	{
		return Rect(min.x, min.y, max.x - min.x, max.y - min.y);
	}

	bool Rect::operator==(const Rect& other) const
	{
		return x == other.x && y == other.y &&
			width == other.width && height == other.height;
	}

	bool Rect::operator!=(const Rect& other) const
	{
		return !(*this == other);
	}
}
