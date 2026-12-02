#include "Vector2.h"
#include "Mathf.h"

namespace IEngine
{
	Vector2 Vector2::One()
	{
		return Vector2(1, 1);
	}

	Vector2 Vector2::Zero()
	{
		return Vector2(0, 0);
	}

	constexpr Vector2 Vector2::operator+(const Vector2& other) const
	{
		return Vector2(x + other.x, y + other.y);
	}

	constexpr Vector2 Vector2::operator-(const Vector2& other) const
	{
		return Vector2(x - other.x, y - other.y);
	}

	constexpr Vector2 Vector2::operator*(float scalar) const
	{
		return Vector2(x * scalar, y * scalar);
	}

	constexpr Vector2 Vector2::operator/(float scalar) const
	{
		return Vector2(x / scalar, y / scalar);
	}

	constexpr bool Vector2::operator==(const Vector2& other) const
	{
		return x == other.x && y == other.y;
	}

	constexpr bool Vector2::operator!=(const Vector2& other) const
	{
		return !(*this == other);
	}

	constexpr float Vector2::Dot(const Vector2& other) const
	{
		return x * other.x + y * other.y;
	}

	constexpr float Vector2::Cross(const Vector2& other) const
	{
		return x * other.y - y * other.x;
	}

	Vector2 Vector2::Normalized() const
	{
		float magnitude = Magnitude();
		if (magnitude == 0.0f)
			return Vector2::Zero();
		return *this / magnitude;
	}

	float Vector2::Magnitude() const
	{
		return Mathf::Sqrt(x * x + y * y);
	}

	float Vector2::DistanceTo(const Vector2 other) const
	{
		return (other - *this).Magnitude();
	}

	Vector2::operator std::string() const
	{
		return ToString();
	}

	std::string Vector2::ToString() const
	{
		return "(" + std::to_string(x) + ", " + std::to_string(y) + ")";
	}

	Vector2 Vector2::Lerp(const Vector2 a, const Vector2 b, float t)
	{
		t = Mathf::Clamp01(t);
		return LerpUnclamped(a, b, t);
	}

	Vector2 Vector2::LerpUnclamped(const Vector2 a, const Vector2 b, float t)
	{
		return a + (b - a) * t;
	}

	Vector2 Vector2::Slerp(const Vector2 a, const Vector2 b, float t)
	{
		t = Mathf::Clamp01(t);
		return SlerpUnclamped(a, b, t);
	}

	Vector2 Vector2::SlerpUnclamped(const Vector2 a, const Vector2 b, float t)
	{
		float magnitudeA = a.Magnitude();
		float magnitudeB = b.Magnitude();

		if (magnitudeA == 0.0f || magnitudeB == 0.0f)
			return LerpUnclamped(a, b, t);

		Vector2 normalizedA = a / magnitudeA;
		Vector2 normalizedB = b / magnitudeB;
		float dot = Mathf::Max(-1.0f, Mathf::Min(1.0f, normalizedA.Dot(normalizedB)));
		float theta = Mathf::Acos(dot) * t;
		Vector2 relative = (normalizedB - normalizedA * dot).Normalized();

		if (relative == Vector2::Zero())
			return LerpUnclamped(a, b, t);

		Vector2 direction = normalizedA * Mathf::Cos(theta) + relative * Mathf::Sin(theta);
		float magnitude = magnitudeA + (magnitudeB - magnitudeA) * t;
		return direction * magnitude;
	}

	Vector2 Vector2::Min(const Vector2 a, const Vector2 b)
	{
		return Vector2(Mathf::Min(a.x, b.x), Mathf::Min(a.y, b.y));
	}

	Vector2 Vector2::Max(const Vector2 a, const Vector2 b)
	{
		return Vector2(Mathf::Max(a.x, b.x), Mathf::Max(a.y, b.y));
	}

	float Vector2::Distance(const Vector2 a, const Vector2 b)
	{
		return (a - b).Magnitude();
	}

	float Vector2::Dot(const Vector2 a, const Vector2 b)
	{
		return a.Dot(b);
	}

	float Vector2::Cross(const Vector2 a, const Vector2 b)
	{
		return a.Cross(b);
	}
}
