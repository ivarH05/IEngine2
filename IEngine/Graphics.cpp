#include "Graphics.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <algorithm>
#include <iostream>
#include <type_traits>
#include "Material.h"
#include "Matrix4x4.h"
#include "Mesh.h"
#include "Camera.h"
#include "Lighting.h"
#include "RendererResourceManager.h"

namespace IEngine
{
	namespace
	{
		GLFWwindow* _window = nullptr;
		bool _glfwInitialized = false;
		Matrix4x4 _viewMatrix = Matrix4x4::Identity();
		Matrix4x4 _projectionMatrix = Matrix4x4::Identity();
		Color _ambientLight = Color::Black();
		RendererResourceManager _rendererResources;

		GLenum ToOpenGLDepthFunction(DepthFunction function)
		{
			switch (function)
			{
			case DepthFunction::Never: return GL_NEVER;
			case DepthFunction::Less: return GL_LESS;
			case DepthFunction::Equal: return GL_EQUAL;
			case DepthFunction::LessOrEqual: return GL_LEQUAL;
			case DepthFunction::Greater: return GL_GREATER;
			case DepthFunction::NotEqual: return GL_NOTEQUAL;
			case DepthFunction::GreaterOrEqual: return GL_GEQUAL;
			case DepthFunction::Always: return GL_ALWAYS;
			default: return GL_LESS;
			}
		}

	}

	bool Graphics::Initialize(int width, int height, const char* title)
	{
		if (_window != nullptr)
			return true;

		if (glfwInit() != GLFW_TRUE)
		{
			std::cerr << "Failed to initialize GLFW\n";
			return false;
		}
		_glfwInitialized = true;

		_window = glfwCreateWindow(width, height, title, nullptr, nullptr);
		if (_window == nullptr)
		{
			std::cerr << "Failed to create window\n";
			Shutdown();
			return false;
		}

		glfwMakeContextCurrent(_window);
		if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
		{
			std::cerr << "Failed to initialize GLAD\n";
			Shutdown();
			return false;
		}

		glViewport(0, 0, width, height);
		return true;
	}

	bool Graphics::IsWindowOpen()
	{
		return _window != nullptr && glfwWindowShouldClose(_window) == GLFW_FALSE;
	}

	GLFWwindow* Graphics::GetWindow()
	{
		return _window;
	}

	void Graphics::PollEvents()
	{
		glfwPollEvents();
	}

	void Graphics::SetAmbientLight(const Color& color)
	{
		_ambientLight = color;
	}

	void Graphics::BeginFrame(double depth)
	{
		_viewMatrix = Camera::GetViewMatrix();
		_projectionMatrix = Camera::GetProjectionMatrix();

		glDepthMask(GL_TRUE);
		glClearColor(_ambientLight.r, _ambientLight.g, _ambientLight.b, _ambientLight.a);
		glClearDepth(depth);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	}

	void Graphics::EndFrame()
	{
		if (_window != nullptr)
			glfwSwapBuffers(_window);
	}

	void Graphics::RenderMesh(const Pointer<Mesh> mesh, const Pointer<Material> material, const Matrix4x4& transform)
	{
		if (_window == nullptr)
			return;

		RendererResourceManager::MaterialResources& materialData = _rendererResources.GetMaterialResources(material);
		if (materialData.shaderProgram == 0)
			return;

		if (material->_depthTestEnabled)
			glEnable(GL_DEPTH_TEST);
		else
			glDisable(GL_DEPTH_TEST);
		glDepthFunc(ToOpenGLDepthFunction(material->_depthFunction));
		glDepthMask(material->_depthWriteEnabled ? GL_TRUE : GL_FALSE);

		glUseProgram(materialData.shaderProgram);
		glUniformMatrix4fv(materialData.transformLocation, 1, GL_TRUE, &transform.m00);
		glUniformMatrix4fv(materialData.modelLocation, 1, GL_TRUE, &transform.m00);
		glUniformMatrix4fv(materialData.viewLocation, 1, GL_TRUE, &_viewMatrix.m00);
		glUniformMatrix4fv(materialData.projectionLocation, 1, GL_TRUE, &_projectionMatrix.m00);
		Vector3 cameraPosition = Camera::GetPosition();
		glUniform3f(materialData.cameraPositionLocation, cameraPosition.x, cameraPosition.y, cameraPosition.z);
		glUniform3f(materialData.worldCameraPositionLocation, cameraPosition.x, cameraPosition.y, cameraPosition.z);
		glUniform3f(materialData.worldAmbientLightLocation, _ambientLight.r, _ambientLight.g, _ambientLight.b);

		GLint maxTextureUnits = 0;
		glGetIntegerv(GL_MAX_TEXTURE_IMAGE_UNITS, &maxTextureUnits);
		GLint nextTextureUnit = 0;
		for (const auto& [name, value] : material->_uniforms)
		{
			GLint location = glGetUniformLocation(materialData.shaderProgram, name.c_str());
			if (location < 0)
				continue;

			std::visit([location, maxTextureUnits, &nextTextureUnit](const auto& uniformValue)
			{
				using T = std::decay_t<decltype(uniformValue)>;
				if constexpr (std::is_same_v<T, int>)
					glUniform1i(location, uniformValue);
				else if constexpr (std::is_same_v<T, float>)
					glUniform1f(location, uniformValue);
				else if constexpr (std::is_same_v<T, Vector2>)
					glUniform2f(location, uniformValue.x, uniformValue.y);
				else if constexpr (std::is_same_v<T, Vector3>)
					glUniform3f(location, uniformValue.x, uniformValue.y, uniformValue.z);
				else if constexpr (std::is_same_v<T, Vector4>)
					glUniform4f(location, uniformValue.x, uniformValue.y, uniformValue.z, uniformValue.w);
				else if constexpr (std::is_same_v<T, Pointer<Texture2D>>)
				{
					if (nextTextureUnit >= maxTextureUnits)
						return;

					const GLuint texture = _rendererResources.GetTexture(uniformValue);
					glActiveTexture(GL_TEXTURE0 + nextTextureUnit);
					glBindTexture(GL_TEXTURE_2D, texture);
					glUniform1i(location, nextTextureUnit++);
				}
			}, value);
		}

		std::vector<LightSourceData> lights = Lighting::GetAllLights();
		GLsizei lightCount = static_cast<GLsizei>(std::min(lights.size(), static_cast<std::size_t>(RendererResourceManager::MaxPointLights)));
		for (GLsizei i = 0; i < lightCount; ++i)
		{
			const LightSourceData& light = lights[static_cast<std::size_t>(i)];
			glUniform3f(materialData.pointLightPositionLocations[i], light.position.x, light.position.y, light.position.z);
			glUniform3f(materialData.pointLightColorLocations[i], light.color.r, light.color.g, light.color.b);
			glUniform1f(materialData.pointLightBrightnessLocations[i], light.brightness);
			glUniform3f(materialData.worldPointLightPositionLocations[i], light.position.x, light.position.y, light.position.z);
			glUniform3f(materialData.worldPointLightColorLocations[i], light.color.r, light.color.g, light.color.b);
			glUniform1f(materialData.worldPointLightBrightnessLocations[i], light.brightness);
		}

		glUniform1i(materialData.pointLightCountLocation, lightCount);
		glUniform1i(materialData.worldPointLightCountLocation, lightCount);

		RendererResourceManager::MeshResources& meshData = _rendererResources.GetMeshResources(mesh);
		glBindVertexArray(meshData.vertexArray);
		glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>((mesh->GetVertices().size() / 9) * 3));
	}

	void Graphics::ReleaseMesh(const Pointer<Mesh> mesh)
	{
		_rendererResources.ReleaseMesh(mesh);
	}

	void Graphics::ReleaseTexture(Texture2D* texture)
	{
		_rendererResources.ReleaseTexture(texture);
	}

	void Graphics::ReleaseMaterial(const Pointer<Material> material)
	{
		_rendererResources.ReleaseMaterial(material);
	}

	void Graphics::Shutdown()
	{
		if (_window != nullptr)
		{
			_rendererResources.Shutdown();
			glfwDestroyWindow(_window);
			_window = nullptr;
		}

		if (_glfwInitialized)
		{
			glfwTerminate();
			_glfwInitialized = false;
		}
	}
}
