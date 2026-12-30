#include "RendererResourceManager.h"
#include <iostream>
#include <limits>
#include "FileManager.h"
#include "Material.h"
#include "Mesh.h"
#include "Texture2D.h"

namespace IEngine
{
	namespace
	{
		GLuint CompileShader(GLenum type, const std::string& source, const std::string& path)
		{
			GLuint shader = glCreateShader(type);
			const char* sourceText = source.c_str();
			glShaderSource(shader, 1, &sourceText, nullptr);
			glCompileShader(shader);

			GLint success = GL_FALSE;
			glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
			if (success == GL_TRUE)
				return shader;

			GLint logLength = 0;
			glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);
			std::string log(static_cast<std::size_t>(logLength), '\0');
			glGetShaderInfoLog(shader, logLength, nullptr, log.data());
			std::cerr << "Failed to compile shader " << path << ":\n" << log << '\n';
			glDeleteShader(shader);
			return 0;
		}

		GLuint CreateMaterialProgram(const Pointer<Material>& material)
		{
			std::string vertexSource = FileManager::ReadTextFile(material->GetVertexShaderPath());
			std::string fragmentSource = FileManager::ReadTextFile(material->GetFragmentShaderPath());
			if (vertexSource.empty() || fragmentSource.empty())
				return 0;

			GLuint vertexShader = CompileShader(GL_VERTEX_SHADER, vertexSource, material->GetVertexShaderPath());
			if (vertexShader == 0)
				return 0;

			GLuint fragmentShader = CompileShader(GL_FRAGMENT_SHADER, fragmentSource, material->GetFragmentShaderPath());
			if (fragmentShader == 0)
			{
				glDeleteShader(vertexShader);
				return 0;
			}

			GLuint lightingShader = 0;
			const std::string& lightingPath = material->GetLightingShaderPath();
			if (!lightingPath.empty())
			{
				const std::string lightingSource = FileManager::ReadTextFile(lightingPath);
				if (!lightingSource.empty())
					lightingShader = CompileShader(GL_FRAGMENT_SHADER, lightingSource, lightingPath);
				if (lightingShader == 0)
				{
					glDeleteShader(vertexShader);
					glDeleteShader(fragmentShader);
					return 0;
				}
			}

			GLuint program = glCreateProgram();
			glAttachShader(program, vertexShader);
			glAttachShader(program, fragmentShader);
			if (lightingShader != 0)
				glAttachShader(program, lightingShader);
			glLinkProgram(program);
			glDeleteShader(vertexShader);
			glDeleteShader(fragmentShader);
			glDeleteShader(lightingShader);

			GLint success = GL_FALSE;
			glGetProgramiv(program, GL_LINK_STATUS, &success);
			if (success != GL_TRUE)
			{
				GLint logLength = 0;
				glGetProgramiv(program, GL_INFO_LOG_LENGTH, &logLength);
				std::string log(static_cast<std::size_t>(logLength), '\0');
				glGetProgramInfoLog(program, logLength, nullptr, log.data());
				std::cerr << "Failed to link material shader program:\n" << log << '\n';
				glDeleteProgram(program);
				return 0;
			}

			return program;
		}
	}

	RendererResourceManager::MeshResources& RendererResourceManager::GetMeshResources(const Pointer<Mesh>& mesh)
	{
		auto [iterator, inserted] = _meshResources.try_emplace(mesh->guid);
		if (inserted)
		{
			MeshResources& resources = iterator->second;
			glGenVertexArrays(1, &resources.vertexArray);
			glGenBuffers(1, &resources.vertexBuffer);
			glBindVertexArray(resources.vertexArray);
			glBindBuffer(GL_ARRAY_BUFFER, resources.vertexBuffer);

			const std::vector<float>& vertices = mesh->GetVertices();
			const std::vector<Vector3>& normals = mesh->GetNormals();
			const std::vector<Vector2>& uvs = mesh->GetUVs();
			std::vector<float> vertexData;
			vertexData.reserve((vertices.size() / 3) * 8);
			for (std::size_t i = 0; i + 8 < vertices.size(); i += 9)
			{
				for (std::size_t vertex = i; vertex < i + 9; vertex += 3)
				{
					const std::size_t vertexIndex = vertex / 3;
					const Vector3 normal = vertexIndex < normals.size() ? normals[vertexIndex] : Vector3::Zero();
					const Vector2 uv = vertexIndex < uvs.size() ? uvs[vertexIndex] : Vector2(0.0f, 0.0f);
					vertexData.insert(vertexData.end(), { vertices[vertex], vertices[vertex + 1], vertices[vertex + 2], normal.x, normal.y, normal.z, uv.x, uv.y });
				}
			}

			glBufferData(GL_ARRAY_BUFFER, vertexData.size() * sizeof(float), vertexData.data(), GL_STATIC_DRAW);
			glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), nullptr);
			glEnableVertexAttribArray(0);
			glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<void*>(3 * sizeof(float)));
			glEnableVertexAttribArray(1);
			glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<void*>(6 * sizeof(float)));
			glEnableVertexAttribArray(2);
			glBindVertexArray(0);
		}

		return iterator->second;
	}

	GLuint RendererResourceManager::GetTexture(const Pointer<Texture2D>& texture)
	{
		if (!texture || !texture->IsLoaded())
			return GetWhiteTexture();

		if (texture->GetWidth() > (std::numeric_limits<GLsizei>::max)()
			|| texture->GetHeight() > (std::numeric_limits<GLsizei>::max)())
		{
			std::cerr << "Texture dimensions exceed the OpenGL limit: " << texture->GetWidth() << 'x' << texture->GetHeight() << '\n';
			return GetWhiteTexture();
		}

		auto [iterator, inserted] = _textureResources.try_emplace(texture->guid);
		TextureResources& resources = iterator->second;
		if (inserted)
		{
			glGenTextures(1, &resources.texture);
			glBindTexture(GL_TEXTURE_2D, resources.texture);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, static_cast<GLsizei>(texture->GetWidth()),
				static_cast<GLsizei>(texture->GetHeight()), 0, GL_RGBA, GL_UNSIGNED_BYTE,
				texture->GetPixelData().data());
		}

		return resources.texture;
	}

	GLuint RendererResourceManager::GetWhiteTexture()
	{
		if (_whiteTexture == 0)
		{
			constexpr std::uint8_t whitePixel[] = { 255, 255, 255, 255 };
			glGenTextures(1, &_whiteTexture);
			glBindTexture(GL_TEXTURE_2D, _whiteTexture);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, whitePixel);
		}

		return _whiteTexture;
	}

	RendererResourceManager::MaterialResources& RendererResourceManager::GetMaterialResources(const Pointer<Material>& material)
	{
		auto [iterator, inserted] = _materialResources.try_emplace(material->guid);
		if (!inserted)
			return iterator->second;

		MaterialResources& resources = iterator->second;
		resources.shaderProgram = CreateMaterialProgram(material);

		if (resources.shaderProgram == 0)
			return iterator->second;

		resources.transformLocation = glGetUniformLocation(resources.shaderProgram, "transformMatrix");
		resources.modelLocation = glGetUniformLocation(resources.shaderProgram, "modelMatrix");
		resources.viewLocation = glGetUniformLocation(resources.shaderProgram, "viewMatrix");
		resources.projectionLocation = glGetUniformLocation(resources.shaderProgram, "projectionMatrix");
		resources.screenLocation = glGetUniformLocation(resources.shaderProgram, "screenMatrix");
		resources.worldCameraPositionLocation = glGetUniformLocation(resources.shaderProgram, "worldData.cameraPosition");
		resources.worldAmbientLightLocation = glGetUniformLocation(resources.shaderProgram, "worldData.ambientLight");
		resources.lightSourceCountLocation = glGetUniformLocation(resources.shaderProgram, "lightSourceCount");
		resources.worldLightSourceCountLocation = glGetUniformLocation(resources.shaderProgram, "worldData.lightSourceCount");
		GLint activeUniformCount = 0;
		GLint maxUniformNameLength = 0;
		glGetProgramiv(resources.shaderProgram, GL_ACTIVE_UNIFORMS, &activeUniformCount);
		glGetProgramiv(resources.shaderProgram, GL_ACTIVE_UNIFORM_MAX_LENGTH, &maxUniformNameLength);
		std::vector<GLchar> uniformName(static_cast<std::size_t>(maxUniformNameLength));
		for (GLint index = 0; index < activeUniformCount; ++index)
		{
			GLsizei nameLength = 0;
			GLint arraySize = 0;
			GLenum type = 0;
			glGetActiveUniform(resources.shaderProgram, static_cast<GLuint>(index), maxUniformNameLength,
				&nameLength, &arraySize, &type, uniformName.data());
			if (type != GL_SAMPLER_2D)
				continue;

			const std::string baseName(uniformName.data(), static_cast<std::size_t>(nameLength));
			const std::size_t arrayIndex = baseName.find("[0]");
			for (GLint element = 0; element < arraySize; ++element)
			{
				std::string name = baseName;
				if (arrayIndex != std::string::npos)
					name.replace(arrayIndex, 3, "[" + std::to_string(element) + "]");
				const GLint location = glGetUniformLocation(resources.shaderProgram, name.c_str());
				if (location >= 0)
					resources.sampler2DUniforms.push_back({ std::move(name), location });
			}
		}
		for (GLsizei i = 0; i < MaxLightSources; ++i)
		{
			std::string prefix = "lightSources[" + std::to_string(i) + "].";
			resources.lightSourcePositionLocations[i] = glGetUniformLocation(resources.shaderProgram, (prefix + "position").c_str());
			resources.lightSourceDirectionLocations[i] = glGetUniformLocation(resources.shaderProgram, (prefix + "direction").c_str());
			resources.lightSourceColorLocations[i] = glGetUniformLocation(resources.shaderProgram, (prefix + "color").c_str());
			resources.lightSourceBrightnessLocations[i] = glGetUniformLocation(resources.shaderProgram, (prefix + "brightness").c_str());
			resources.lightSourceTypeLocations[i] = glGetUniformLocation(resources.shaderProgram, (prefix + "type").c_str());

			std::string worldPrefix = "worldData.lightSources[" + std::to_string(i) + "].";
			resources.worldLightSourcePositionLocations[i] = glGetUniformLocation(resources.shaderProgram, (worldPrefix + "position").c_str());
			resources.worldLightSourceDirectionLocations[i] = glGetUniformLocation(resources.shaderProgram, (worldPrefix + "direction").c_str());
			resources.worldLightSourceColorLocations[i] = glGetUniformLocation(resources.shaderProgram, (worldPrefix + "color").c_str());
			resources.worldLightSourceBrightnessLocations[i] = glGetUniformLocation(resources.shaderProgram, (worldPrefix + "brightness").c_str());
			resources.worldLightSourceTypeLocations[i] = glGetUniformLocation(resources.shaderProgram, (worldPrefix + "type").c_str());
		}

		return iterator->second;
	}

	void RendererResourceManager::ReleaseMesh(const Pointer<Mesh>& mesh)
	{
		if (!mesh)
			return;

		auto iterator = _meshResources.find(mesh->guid);
		if (iterator == _meshResources.end())
			return;

		glDeleteVertexArrays(1, &iterator->second.vertexArray);
		glDeleteBuffers(1, &iterator->second.vertexBuffer);
		_meshResources.erase(iterator);
	}

	void RendererResourceManager::ReleaseTexture(Texture2D* texture)
	{
		if (!texture)
			return;

		auto iterator = _textureResources.find(texture->guid);
		if (iterator == _textureResources.end())
			return;

		if (iterator->second.texture != 0)
			glDeleteTextures(1, &iterator->second.texture);
		_textureResources.erase(iterator);
	}

	void RendererResourceManager::ReleaseMaterial(const Pointer<Material>& material)
	{
		if (!material)
			return;

		auto iterator = _materialResources.find(material->guid);
		if (iterator == _materialResources.end())
			return;

		if (iterator->second.shaderProgram != 0)
			glDeleteProgram(iterator->second.shaderProgram);
		_materialResources.erase(iterator);
	}

	void RendererResourceManager::Shutdown()
	{
		for (const auto& [guid, resources] : _meshResources)
		{
			glDeleteVertexArrays(1, &resources.vertexArray);
			glDeleteBuffers(1, &resources.vertexBuffer);
		}
		_meshResources.clear();

		for (const auto& [guid, resources] : _textureResources)
		{
			if (resources.texture != 0)
				glDeleteTextures(1, &resources.texture);
		}
		_textureResources.clear();

		if (_whiteTexture != 0)
		{
			glDeleteTextures(1, &_whiteTexture);
			_whiteTexture = 0;
		}

		for (const auto& [guid, resources] : _materialResources)
		{
			if (resources.shaderProgram != 0)
				glDeleteProgram(resources.shaderProgram);
		}
		_materialResources.clear();
	}
}
