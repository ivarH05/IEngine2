#include "MaterialDataUploader.h"
#include <algorithm>
#include <iostream>
#include <type_traits>

namespace IEngine
{
	namespace
	{
		void PushInt(GLint location, int value)
		{
			glUniform1i(location, value);
		}

		void PushFloat(GLint location, float value)
		{
			glUniform1f(location, value);
		}

		void PushVector(GLint location, const Vector2& vector)
		{
			glUniform2f(location, vector.x, vector.y);
		}

		void PushVector(GLint location, const Vector3& vector)
		{
			glUniform3f(location, vector.x, vector.y, vector.z);
		}

		void PushVector(GLint location, const Vector4& vector)
		{
			glUniform4f(location, vector.x, vector.y, vector.z, vector.w);
		}

		void PushColor(GLint location, const Color& color)
		{
			glUniform4f(location, color.r, color.g, color.b, color.a);
		}

		void PushMatrix(GLint location, const Matrix4x4& matrix)
		{
			glUniformMatrix4fv(location, 1, GL_TRUE, &matrix.m00);
		}
	}

	void MaterialDataUploader::PushTransformData(const RendererResourceManager::MaterialResources& materialData,
		const Matrix4x4& transform, const Matrix4x4& viewMatrix, const Matrix4x4& projectionMatrix,
		const Matrix4x4& screenMatrix, const Vector3& cameraPosition)
	{
		PushMatrix(materialData.transformLocation, transform);
		PushMatrix(materialData.modelLocation, transform);
		PushMatrix(materialData.viewLocation, viewMatrix);
		PushMatrix(materialData.projectionLocation, projectionMatrix);
		PushMatrix(materialData.screenLocation, screenMatrix);
		PushVector(materialData.worldCameraPositionLocation, cameraPosition);
	}

	bool MaterialDataUploader::PushUniforms(RendererResourceManager& resources, const Pointer<Material>& material,
		unsigned int shaderProgram, const std::vector<std::string>& reservedSamplers)
	{
		GLint maxTextureUnits = 0;
		glGetIntegerv(GL_MAX_TEXTURE_IMAGE_UNITS, &maxTextureUnits);
		maxTextureUnits = std::max(0, maxTextureUnits - static_cast<GLint>(reservedSamplers.size()));
		GLint nextTextureUnit = 0;
		bool textureUnitsExhausted = false;
		const auto& samplerUniforms = resources.GetMaterialResources(material).sampler2DUniforms;
		const bool hasUnassignedSampler = std::any_of(samplerUniforms.begin(), samplerUniforms.end(), [&material, &reservedSamplers](const auto& sampler)
		{
			return std::find(reservedSamplers.begin(), reservedSamplers.end(), sampler.name) == reservedSamplers.end()
				&& material->_uniforms.find(sampler.name) == material->_uniforms.end();
		});
		if (hasUnassignedSampler)
		{
			if (maxTextureUnits > 0)
			{
				PushDefaultTextures(resources, material, samplerUniforms, reservedSamplers);
				nextTextureUnit = 1;
			}
			else
				textureUnitsExhausted = true;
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
		const std::vector<std::string>& reservedSamplers)
	{
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, resources.GetTexture(Pointer<Texture2D>{}));
		for (const auto& sampler : samplerUniforms)
		{
			if (std::find(reservedSamplers.begin(), reservedSamplers.end(), sampler.name) == reservedSamplers.end()
				&& material->_uniforms.find(sampler.name) == material->_uniforms.end())
				PushInt(sampler.location, 0);
		}
	}

	void MaterialDataUploader::PushUniform(RendererResourceManager& resources, const std::string& name, const Material::UniformValue& value,
		unsigned int shaderProgram, GLint maxTextureUnits, GLint& nextTextureUnit, bool& textureUnitsExhausted)
	{
		const GLint location = glGetUniformLocation(shaderProgram, name.c_str());
		if (location < 0)
			return;

		if (std::holds_alternative<int>(value))
			PushInt(location, std::get<int>(value));
		if (std::holds_alternative<float>(value))
			PushFloat(location, std::get<float>(value));

		std::visit([&resources, location, maxTextureUnits, &nextTextureUnit, &textureUnitsExhausted](const auto& uniformValue)
		{
			using T = std::decay_t<decltype(uniformValue)>;
			if constexpr (std::is_base_of_v<Vector2, T>)
				PushVector(location, uniformValue);
			else if constexpr (std::is_base_of_v<Vector3, T>)
				PushVector(location, uniformValue);
			else if constexpr (std::is_base_of_v<Vector4, T>)
				PushVector(location, uniformValue);
			else if constexpr (std::is_base_of_v<Color, T>)
				PushColor(location, uniformValue);
			else if constexpr (std::is_base_of_v<Pointer<Texture2D>, T>)
			{
				if (nextTextureUnit >= maxTextureUnits)
				{
					textureUnitsExhausted = true;
					return;
				}

				const GLuint texture = resources.GetTexture(uniformValue);
				glActiveTexture(GL_TEXTURE0 + nextTextureUnit);
				glBindTexture(GL_TEXTURE_2D, texture);
				PushInt(location, nextTextureUnit++);
			}
		}, value);
	}
}
