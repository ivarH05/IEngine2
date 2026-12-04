#include "PointLight.h"

namespace IEngine
{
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
