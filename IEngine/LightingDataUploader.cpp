#include "LightingDataUploader.h"
#include <algorithm>
#include <vector>
#include "Lighting.h"

namespace IEngine
{
	namespace
	{
		Color _ambientLight = Color::Black();

		void PushInt(GLint location, int value)
		{
			glUniform1i(location, value);
		}

		void PushFloat(GLint location, float value)
		{
			glUniform1f(location, value);
		}

		void PushVector(GLint location, const Vector3& vector)
		{
			glUniform3f(location, vector.x, vector.y, vector.z);
		}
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
		PushVector(materialData.worldAmbientLightLocation, Vector3(_ambientLight.r, _ambientLight.g, _ambientLight.b));

		const std::vector<LightSourceData> lights = Lighting::GetAllLights();
		GLsizei lightCount = static_cast<GLsizei>(std::min(lights.size(), static_cast<std::size_t>(RendererResourceManager::MaxLightSources)));
		for (GLsizei i = 0; i < lightCount; ++i)
		{
			PushLight(materialData, lights[static_cast<std::size_t>(i)], i);
		}

		PushInt(materialData.lightSourceCountLocation, lightCount);
		PushInt(materialData.worldLightSourceCountLocation, lightCount);
	}

	void LightingDataUploader::PushLight(const RendererResourceManager::MaterialResources& materialData, const LightSourceData& light, GLsizei index)
	{
		const Vector3 color(light.color.r, light.color.g, light.color.b);
		PushVector(materialData.lightSourcePositionLocations[index], light.position);
		PushVector(materialData.lightSourceDirectionLocations[index], light.direction);
		PushVector(materialData.lightSourceColorLocations[index], color);
		PushFloat(materialData.lightSourceBrightnessLocations[index], light.brightness);
		PushInt(materialData.lightSourceTypeLocations[index], static_cast<int>(light.type));
		PushVector(materialData.worldLightSourcePositionLocations[index], light.position);
		PushVector(materialData.worldLightSourceDirectionLocations[index], light.direction);
		PushVector(materialData.worldLightSourceColorLocations[index], color);
		PushFloat(materialData.worldLightSourceBrightnessLocations[index], light.brightness);
		PushInt(materialData.worldLightSourceTypeLocations[index], static_cast<int>(light.type));
	}
}
