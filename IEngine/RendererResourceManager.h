#pragma once
#include <glad/glad.h>
#include <array>
#include <cstddef>
#include <string>
#include <unordered_map>
#include <vector>
#include "Pointer.h"

namespace IEngine
{
	class Material;
	class Mesh;
	class Texture2D;

	class RendererResourceManager
	{
	public:
		static constexpr GLsizei MaxLightSources = 16;

		struct MeshResources
		{
			GLuint vertexArray = 0;
			GLuint vertexBuffer = 0;
		};

		struct TextureResources
		{
			GLuint texture = 0;
		};

		struct MaterialResources
		{
			struct SamplerUniform
			{
				std::string name;
				GLint location = -1;
			};

			GLuint shaderProgram = 0;
			std::vector<SamplerUniform> sampler2DUniforms;
			GLint transformLocation = -1;
			GLint modelLocation = -1;
			GLint viewLocation = -1;
			GLint projectionLocation = -1;
			GLint screenLocation = -1;
			GLint worldCameraPositionLocation = -1;
			GLint worldAmbientLightLocation = -1;
			GLint lightSourceCountLocation = -1;
			GLint worldLightSourceCountLocation = -1;
			std::array<GLint, MaxLightSources> lightSourcePositionLocations{};
			std::array<GLint, MaxLightSources> lightSourceDirectionLocations{};
			std::array<GLint, MaxLightSources> lightSourceColorLocations{};
			std::array<GLint, MaxLightSources> lightSourceBrightnessLocations{};
			std::array<GLint, MaxLightSources> lightSourceTypeLocations{};
			std::array<GLint, MaxLightSources> worldLightSourcePositionLocations{};
			std::array<GLint, MaxLightSources> worldLightSourceDirectionLocations{};
			std::array<GLint, MaxLightSources> worldLightSourceColorLocations{};
			std::array<GLint, MaxLightSources> worldLightSourceBrightnessLocations{};
			std::array<GLint, MaxLightSources> worldLightSourceTypeLocations{};
		};

		MeshResources& GetMeshResources(const Pointer<Mesh>& mesh);
		GLuint GetTexture(const Pointer<Texture2D>& texture);
		MaterialResources& GetMaterialResources(const Pointer<Material>& material);
		void ReleaseMesh(const Pointer<Mesh>& mesh);
		void ReleaseTexture(Texture2D* texture);
		void ReleaseMaterial(const Pointer<Material>& material);
		void Shutdown();

	private:
		GLuint GetWhiteTexture();

		std::unordered_map<std::size_t, MeshResources> _meshResources;
		std::unordered_map<std::size_t, TextureResources> _textureResources;
		std::unordered_map<std::size_t, MaterialResources> _materialResources;
		GLuint _whiteTexture = 0;
	};
}
