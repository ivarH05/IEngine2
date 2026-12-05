#include "RendererResourceManager.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include "Material.h"
#include "Mesh.h"

namespace IEngine
{
	namespace
	{
		std::string ReadTextFile(const std::string& path)
		{
			std::ifstream file(path);
			if (!file)
			{
				std::cerr << "Failed to open shader file: " << path << '\n';
				return {};
			}

			std::stringstream buffer;
			buffer << file.rdbuf();
			return buffer.str();
		}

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
			std::string vertexSource = ReadTextFile(material->GetVertexShaderPath());
			std::string fragmentSource = ReadTextFile(material->GetFragmentShaderPath());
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

			GLuint program = glCreateProgram();
			glAttachShader(program, vertexShader);
			glAttachShader(program, fragmentShader);
			glLinkProgram(program);
			glDeleteShader(vertexShader);
			glDeleteShader(fragmentShader);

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
			std::vector<float> vertexData;
			vertexData.reserve(vertices.size() * 2);
			for (std::size_t i = 0; i + 8 < vertices.size(); i += 9)
			{
				for (std::size_t vertex = i; vertex < i + 9; vertex += 3)
				{
					std::size_t normalIndex = vertex / 3;
					Vector3 normal = normalIndex < normals.size() ? normals[normalIndex] : Vector3::Zero();
					vertexData.insert(vertexData.end(), { vertices[vertex], vertices[vertex + 1], vertices[vertex + 2], normal.x, normal.y, normal.z });
				}
			}

			glBufferData(GL_ARRAY_BUFFER, vertexData.size() * sizeof(float), vertexData.data(), GL_STATIC_DRAW);
			glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), nullptr);
			glEnableVertexAttribArray(0);
			glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), reinterpret_cast<void*>(3 * sizeof(float)));
			glEnableVertexAttribArray(1);
			glBindVertexArray(0);
		}

		return iterator->second;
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
		resources.cameraPositionLocation = glGetUniformLocation(resources.shaderProgram, "cameraPosition");
		resources.worldCameraPositionLocation = glGetUniformLocation(resources.shaderProgram, "worldData.cameraPosition");
		resources.worldAmbientLightLocation = glGetUniformLocation(resources.shaderProgram, "worldData.ambientLight");
		resources.pointLightCountLocation = glGetUniformLocation(resources.shaderProgram, "pointLightCount");
		resources.worldPointLightCountLocation = glGetUniformLocation(resources.shaderProgram, "worldData.pointLightCount");
		for (GLsizei i = 0; i < MaxPointLights; ++i)
		{
			std::string prefix = "pointLights[" + std::to_string(i) + "].";
			resources.pointLightPositionLocations[i] = glGetUniformLocation(resources.shaderProgram, (prefix + "position").c_str());
			resources.pointLightColorLocations[i] = glGetUniformLocation(resources.shaderProgram, (prefix + "color").c_str());
			resources.pointLightBrightnessLocations[i] = glGetUniformLocation(resources.shaderProgram, (prefix + "brightness").c_str());

			std::string worldPrefix = "worldData.pointLights[" + std::to_string(i) + "].";
			resources.worldPointLightPositionLocations[i] = glGetUniformLocation(resources.shaderProgram, (worldPrefix + "position").c_str());
			resources.worldPointLightColorLocations[i] = glGetUniformLocation(resources.shaderProgram, (worldPrefix + "color").c_str());
			resources.worldPointLightBrightnessLocations[i] = glGetUniformLocation(resources.shaderProgram, (worldPrefix + "brightness").c_str());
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

		for (const auto& [guid, resources] : _materialResources)
		{
			if (resources.shaderProgram != 0)
				glDeleteProgram(resources.shaderProgram);
		}
		_materialResources.clear();
	}
}
