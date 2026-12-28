#pragma once
#include "LightSourceData.h"
#include <vector>

namespace IEngine
{
	class Light;

	class Lighting
	{
	public:
		static void RegisterLight(Light* light);
		static void UnregisterLight(Light* light);
		static std::vector<LightSourceData> GetAllLights();

	private:
		static std::vector<Light*> _registeredLights;
	};
}