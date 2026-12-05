#pragma once
#include "Color.h"
#include "Vector3.h"

namespace IEngine
{
	struct LightSourceData
	{
		Vector3 position = Vector3::Zero();
		Color color = Color::White();
		float brightness = 0.0f;

		LightSourceData() = default;
		LightSourceData(const Vector3& position, const Color& color, float brightness);
	};
}
