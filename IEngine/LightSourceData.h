#pragma once
#include "Color.h"
#include "Vector3.h"

namespace IEngine
{
	enum class LightSourceType
	{
		PointLight = 0,
		DirectionalLight = 1,
	};

	struct LightSourceData
	{
	public:
		Vector3 position = Vector3::Zero();
		Vector3 direction = Vector3::Forwards();
		Color color = Color::White();
		float brightness = 0.0f;
		LightSourceType type = LightSourceType::PointLight;

		LightSourceData() = default;
		explicit LightSourceData(LightSourceType type);
	};
}
