#include "DirectionalLight.h"
#include "Transform.h"

namespace IEngine
{
	LightSourceData DirectionalLight::GetLightSourceData() const
	{
		LightSourceData data(LightSourceType::DirectionalLight);
		data.position = transform->GetPosition();
		data.direction = transform->Forwards();
		data.color = _color;
		data.brightness = _brightness;
		return data;
	}

	float DirectionalLight::GetBrightness() const
	{
		return _brightness;
	}

	void DirectionalLight::SetBrightness(float value)
	{
		_brightness = value;
	}

	Color DirectionalLight::GetColor() const
	{
		return _color;
	}

	void DirectionalLight::SetColor(const Color& value)
	{
		_color = value;
	}
}
