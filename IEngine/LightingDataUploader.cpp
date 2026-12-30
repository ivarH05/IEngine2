#include "LightingDataUploader.h"
#include <algorithm>
#include <vector>
#include "Graphics.h"
#include "Lighting.h"

namespace IEngine
{
	namespace
	{
		Color _ambientLight = Color::Black();
	}

	void LightingDataUploader::SetAmbientLight(const Color& color)
	{
		_ambientLight = color;
	}

	const Color& LightingDataUploader::GetAmbientLight()
	{
		return _ambientLight;
	}

	void LightingDataUploader::PushLightData(const RendererResourceManager::MaterialResources& materialData)
	{
		Graphics::PushUniform(materialData.worldAmbientLightLocation, Vector3(_ambientLight.r, _ambientLight.g, _ambientLight.b));

		const std::vector<LightSourceData> lights = Lighting::GetAllLights();
		GLsizei lightCount = static_cast<GLsizei>(std::min(lights.size(), static_cast<std::size_t>(RendererResourceManager::MaxLightSources)));
		for (GLsizei i = 0; i < lightCount; ++i)
		{
			PushLight(materialData, lights[static_cast<std::size_t>(i)], i);
		}

		Graphics::PushUniform(materialData.lightSourceCountLocation, lightCount);
		Graphics::PushUniform(materialData.worldLightSourceCountLocation, lightCount);
	}

	void LightingDataUploader::PushLight(const RendererResourceManager::MaterialResources& materialData, const LightSourceData& light, GLsizei index)
	{
		const Vector3 color(light.color.r, light.color.g, light.color.b);
		Graphics::PushUniform(materialData.lightSourcePositionLocations[index], light.position);
		Graphics::PushUniform(materialData.lightSourceDirectionLocations[index], light.direction);
		Graphics::PushUniform(materialData.lightSourceColorLocations[index], color);
		Graphics::PushUniform(materialData.lightSourceBrightnessLocations[index], light.brightness);
		Graphics::PushUniform(materialData.lightSourceTypeLocations[index], static_cast<int>(light.type));
		Graphics::PushUniform(materialData.worldLightSourcePositionLocations[index], light.position);
		Graphics::PushUniform(materialData.worldLightSourceDirectionLocations[index], light.direction);
		Graphics::PushUniform(materialData.worldLightSourceColorLocations[index], color);
		Graphics::PushUniform(materialData.worldLightSourceBrightnessLocations[index], light.brightness);
		Graphics::PushUniform(materialData.worldLightSourceTypeLocations[index], static_cast<int>(light.type));
	}
}
