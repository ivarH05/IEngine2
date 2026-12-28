#include "Light.h"
#include "Lighting.h"

namespace IEngine
{
	void Light::Awake()
	{
		Lighting::RegisterLight(this);
	}

	void Light::OnDestruction()
	{
		Lighting::UnregisterLight(this);
	}

	LightSourceData Light::GetLightSourceData() const
	{
		return LightSourceData();
	}
}
