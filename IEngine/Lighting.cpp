#include "Lighting.h"
#include "Light.h"
#include "Transform.h"
#include <algorithm>

namespace IEngine
{
	std::vector<Light*> Lighting::_registeredLights;

	void Lighting::RegisterLight(Light* light)
	{
		if (light != nullptr && std::find(_registeredLights.begin(), _registeredLights.end(), light) == _registeredLights.end())
			_registeredLights.push_back(light);
	}

	void Lighting::UnregisterLight(Light* light)
	{
		_registeredLights.erase(std::remove(_registeredLights.begin(), _registeredLights.end(), light), _registeredLights.end());
	}

	std::vector<LightSourceData> Lighting::GetAllLights()
	{
		std::vector<LightSourceData> lights;
		for (Light* light : _registeredLights)
		{
			if (light == nullptr || light->transform == nullptr || !light->IsEnabled() || !light->transform->IsActive())
				continue;

			lights.push_back(light->GetLightSourceData());
		}

		return lights;
	}
}