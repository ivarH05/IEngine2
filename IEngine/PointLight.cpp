#include "PointLight.h"
#include "Lighting.h"

namespace IEngine
{
	PointLight::PointLight()
	{
		Lighting::RegisterLight(this);
	}

	PointLight::~PointLight()
	{
		Lighting::UnregisterLight(this);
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
