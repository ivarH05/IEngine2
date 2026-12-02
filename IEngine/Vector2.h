#pragma once
#include <string>

namespace IEngine
{
	struct Vector2
	{
	public:
		float x, y = 0;

		constexpr Vector2() : x(0), y(0) { }

		constexpr Vector2(float x, float y) :
			x(x),
			y(y)
		{ }

		static Vector2 Zero();
		static Vector2 One();

		constexpr Vector2 operator+(const Vector2& other) const;
		constexpr Vector2 operator-(const Vector2& other) const;
		constexpr Vector2 operator*(float scalar) const;
		constexpr Vector2 operator/(float scalar) const;
		constexpr bool operator==(const Vector2& other) const;
		constexpr bool operator!=(const Vector2& other) const;

		constexpr float Dot(const Vector2& other) const;
		constexpr float Cross(const Vector2& other) const;
		Vector2 Normalized() const;

		float Magnitude() const;
		float DistanceTo(const Vector2 other) const;

		operator std::string() const;
		std::string ToString() const;

		static Vector2 Lerp(const Vector2 a, const Vector2 b, float t);
		static Vector2 LerpUnclamped(const Vector2 a, const Vector2 b, float t);
		static Vector2 Slerp(const Vector2 a, const Vector2 b, float t);
		static Vector2 SlerpUnclamped(const Vector2 a, const Vector2 b, float t);

		static Vector2 Min(const Vector2 a, const Vector2 b);
		static Vector2 Max(const Vector2 a, const Vector2 b);

		static float Distance(const Vector2 a, const Vector2 b);
		static float Dot(const Vector2 a, const Vector2 b);
		static float Cross(const Vector2 a, const Vector2 b);
	};
}
