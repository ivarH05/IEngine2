#pragma once
#include "Color.h"
#include "LightSourceData.h"
#include "RendererResourceManager.h"

namespace IEngine
{
	class LightingDataUploader
	{
	public:
		static void SetAmbientLight(const Color& color);
		static const Color& GetAmbientLight();
		static void PushLightData(const RendererResourceManager::MaterialResources& materialData);

	private:
		static void PushLight(const RendererResourceManager::MaterialResources& materialData, const LightSourceData& light, GLsizei index);
	};
}
