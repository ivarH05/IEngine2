#include "MaterialDataUploader.h"
#include <algorithm>
#include <iostream>
#include <type_traits>
#include "Graphics.h"

namespace IEngine
{

	void MaterialDataUploader::PushTransformData(const RendererResourceManager::MaterialResources& materialData,
		const Matrix4x4& transform, const Matrix4x4& viewMatrix, const Matrix4x4& projectionMatrix,
		const Matrix4x4& screenMatrix, const Vector3& cameraPosition)
	{
		Graphics::PushUniform(materialData.transformLocation, transform);
		Graphics::PushUniform(materialData.modelLocation, transform);
		Graphics::PushUniform(materialData.viewLocation, viewMatrix);
		Graphics::PushUniform(materialData.projectionLocation, projectionMatrix);
		Graphics::PushUniform(materialData.screenLocation, screenMatrix);
		Graphics::PushUniform(materialData.worldCameraPositionLocation, cameraPosition);
	}

	bool MaterialDataUploader::PushUniforms(RendererResourceManager& resources, const Pointer<Material>& material,
		unsigned int shaderProgram, const std::vector<std::string>& reservedSamplers)
	{
		return PushUniforms(resources, material, shaderProgram, reservedSamplers, nullptr);
	}

	bool MaterialDataUploader::PushUniforms(RendererResourceManager& resources, const Pointer<Material>& material,
		unsigned int shaderProgram, const std::vector<std::string>& reservedSamplers, const Pointer<Material>& sharedMaterial)
	{
		GLint maxTextureUnits = 0;
		glGetIntegerv(GL_MAX_TEXTURE_IMAGE_UNITS, &maxTextureUnits);
		maxTextureUnits = std::max(0, maxTextureUnits - static_cast<GLint>(reservedSamplers.size()));
		GLint nextTextureUnit = 0;
		bool textureUnitsExhausted = false;
		const auto& samplerUniforms = resources.GetMaterialResources(material).sampler2DUniforms;
		const bool hasUnassignedSampler = std::any_of(samplerUniforms.begin(), samplerUniforms.end(), [&material, &reservedSamplers, &sharedMaterial](const auto& sampler)
		{
			return std::find(reservedSamplers.begin(), reservedSamplers.end(), sampler.name) == reservedSamplers.end()
				&& material->_uniforms.find(sampler.name) == material->_uniforms.end()
				&& (!sharedMaterial || sharedMaterial->_uniforms.find(sampler.name) == sharedMaterial->_uniforms.end());
		});
		if (hasUnassignedSampler)
		{
			if (maxTextureUnits > 0)
			{
				PushDefaultTextures(resources, material, samplerUniforms, reservedSamplers, sharedMaterial);
				nextTextureUnit = 1;
			}
			else
				textureUnitsExhausted = true;
		}
		if (sharedMaterial)
		{
			for (const auto& [name, value] : sharedMaterial->_uniforms)
			{
				if (material->_uniforms.find(name) == material->_uniforms.end() &&
					std::find(reservedSamplers.begin(), reservedSamplers.end(), name) == reservedSamplers.end())
					PushUniform(resources, name, value, shaderProgram, maxTextureUnits, nextTextureUnit, textureUnitsExhausted);
			}
		}
		for (const auto& [name, value] : material->_uniforms)
		{
			if (std::find(reservedSamplers.begin(), reservedSamplers.end(), name) == reservedSamplers.end())
				PushUniform(resources, name, value, shaderProgram, maxTextureUnits, nextTextureUnit, textureUnitsExhausted);
		}
		if (textureUnitsExhausted)
			std::cerr << "Not enough texture units for material shader program " << shaderProgram << '\n';
		return !textureUnitsExhausted;
	}

	void MaterialDataUploader::PushDefaultTextures(RendererResourceManager& resources, const Pointer<Material>& material,
		const std::vector<RendererResourceManager::MaterialResources::SamplerUniform>& samplerUniforms,
		const std::vector<std::string>& reservedSamplers, const Pointer<Material>& sharedMaterial)
	{
		Graphics::BindTexture2D(0, resources.GetTexture(Pointer<Texture2D>{}));
		for (const auto& sampler : samplerUniforms)
		{
			if (std::find(reservedSamplers.begin(), reservedSamplers.end(), sampler.name) == reservedSamplers.end()
				&& material->_uniforms.find(sampler.name) == material->_uniforms.end()
				&& (!sharedMaterial || sharedMaterial->_uniforms.find(sampler.name) == sharedMaterial->_uniforms.end()))
				Graphics::PushUniform(sampler.location, 0);
		}
	}

	void MaterialDataUploader::PushUniform(RendererResourceManager& resources, const std::string& name, const Material::UniformValue& value,
		unsigned int shaderProgram, GLint maxTextureUnits, GLint& nextTextureUnit, bool& textureUnitsExhausted)
	{
		const GLint location = Graphics::GetUniformLocation(shaderProgram, name.c_str());
		if (location < 0)
			return;

		std::visit([&resources, location, maxTextureUnits, &nextTextureUnit, &textureUnitsExhausted](const auto& uniformValue)
		{
			using T = std::decay_t<decltype(uniformValue)>;
			if constexpr (!std::is_same_v<Pointer<Texture2D>, T>)
				Graphics::PushUniform(location, uniformValue);
			else
			{
				if (nextTextureUnit >= maxTextureUnits)
				{
					textureUnitsExhausted = true;
					return;
				}

				const GLuint texture = resources.GetTexture(uniformValue);
				Graphics::PushTexture(location, nextTextureUnit++, texture);
			}
		}, value);
	}
}
