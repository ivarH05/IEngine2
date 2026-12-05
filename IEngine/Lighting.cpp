#include "Lighting.h"
#include "PointLight.h"
#include "Transform.h"
#include <algorithm>

namespace IEngine
{
	std::vector<PointLight*> Lighting::_registeredLights;

	void Lighting::RegisterLight(PointLight* light)
	{
		if (light != nullptr && std::find(_registeredLights.begin(), _registeredLights.end(), light) == _registeredLights.end())
			_registeredLights.push_back(light);
	}

	void Lighting::UnregisterLight(PointLight* light)
	{
		_registeredLights.erase(std::remove(_registeredLights.begin(), _registeredLights.end(), light), _registeredLights.end());
	}

	std::vector<LightSourceData> Lighting::GetAllLights()
	{
		std::vector<LightSourceData> lights;
		for (PointLight* light : _registeredLights)
		{
			if (light == nullptr || light->transform == nullptr || !light->IsEnabled() || !light->transform->IsActive())
				continue;

			lights.emplace_back(light->transform->GetPosition(), light->GetColor(), light->GetBrightness());
		}

		return lights;
	}
}