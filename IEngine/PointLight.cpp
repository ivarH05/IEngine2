#include "PointLight.h"
#include "Transform.h"

namespace IEngine
{
	LightSourceData PointLight::GetLightSourceData() const
	{
		LightSourceData data(LightSourceType::PointLight);
		data.position = transform->GetPosition();
		data.color = _color;
		data.brightness = _brightness;
		return data;
	}

	float PointLight::GetBrightness() const
	{
		return _brightness;
	}

	void PointLight::SetBrightness(float value)
	{
		_brightness = value;
	}

	Color PointLight::GetColor() const
	{
		return _color;
	}

	void PointLight::SetColor(const Color& value)
	{
		_color = value;
	}
}
