#pragma once
#include <string>
#include <vector>
#include "Material.h"
#include "Matrix4x4.h"
#include "Pointer.h"
#include "RendererResourceManager.h"

namespace IEngine
{
	class MaterialDataUploader
	{
	public:
		static void PushTransformData(const RendererResourceManager::MaterialResources& materialData,
			const Matrix4x4& transform, const Matrix4x4& viewMatrix, const Matrix4x4& projectionMatrix,
			const Matrix4x4& screenMatrix, const Vector3& cameraPosition);
		static bool PushUniforms(RendererResourceManager& resources, const Pointer<Material>& material,
			unsigned int shaderProgram, const std::vector<std::string>& reservedSamplers = {});
		static bool PushUniforms(RendererResourceManager& resources, const Pointer<Material>& material,
			unsigned int shaderProgram, const std::vector<std::string>& reservedSamplers,
			const Pointer<Material>& sharedMaterial);

	private:
		static void PushDefaultTextures(RendererResourceManager& resources, const Pointer<Material>& material,
			const std::vector<RendererResourceManager::MaterialResources::SamplerUniform>& samplerUniforms,
			const std::vector<std::string>& reservedSamplers, const Pointer<Material>& sharedMaterial);
		static void PushUniform(RendererResourceManager& resources, const std::string& name, const Material::UniformValue& value,
			unsigned int shaderProgram, GLint maxTextureUnits, GLint& nextTextureUnit, bool& textureUnitsExhausted);
	};
}
