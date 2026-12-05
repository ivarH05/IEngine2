#pragma once
#include "LightSourceData.h"
#include <vector>

namespace IEngine
{
	class PointLight;

	class Lighting
	{
	public:
		static void RegisterLight(PointLight* light);
		static void UnregisterLight(PointLight* light);
		static std::vector<LightSourceData> GetAllLights();

	private:
		static std::vector<PointLight*> _registeredLights;
	};
}