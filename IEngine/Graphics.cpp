#include "Graphics.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <algorithm>
#include <iostream>
#include <type_traits>
#include <vector>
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
		int _framebufferWidth = 1;
		int _framebufferHeight = 1;
		Matrix4x4 _viewMatrix = Matrix4x4::Identity();
		Matrix4x4 _projectionMatrix = Matrix4x4::Identity();
		Color _ambientLight = Color::Black();
		RendererResourceManager _rendererResources;
		struct TransparentDraw
		{
			Pointer<Mesh> mesh;
			Pointer<Material> material;
			Matrix4x4 transform;
			float cameraDepth;
		};
		std::vector<TransparentDraw> _transparentDraws;

		void FramebufferSizeCallback(GLFWwindow*, int width, int height)
		{
			_framebufferWidth = width;
			_framebufferHeight = height;
			glViewport(0, 0, width, height);
		}

		Matrix4x4 GetScreenMatrix()
		{
			if (_framebufferWidth <= 0 || _framebufferHeight <= 0)
				return Matrix4x4::Identity();

			return Matrix4x4(
				2.0f / _framebufferWidth, 0.0f, 0.0f, -1.0f,
				0.0f, 2.0f / _framebufferHeight, 0.0f, -1.0f,
				0.0f, 0.0f, 1.0f, 0.0f,
				0.0f, 0.0f, 0.0f, 1.0f);
		}

		void QuickSortTransparentDraws(std::vector<TransparentDraw>& draws,
			std::vector<TransparentDraw>::difference_type low,
			std::vector<TransparentDraw>::difference_type high)
		{
			while (low < high)
			{
				auto left = low;
				auto right = high;
				const float pivot = draws[low + (high - low) / 2].cameraDepth;

				while (left <= right)
				{
					while (left <= right && draws[left].cameraDepth < pivot)
						++left;
					while (left <= right && draws[right].cameraDepth > pivot)
						--right;

					if (left <= right)
					{
						std::swap(draws[left], draws[right]);
						++left;
						--right;
					}
				}

				if (right - low < high - left)
				{
					if (low < right)
						QuickSortTransparentDraws(draws, low, right);
					low = left;
				}
				else
				{
					if (left < high)
						QuickSortTransparentDraws(draws, left, high);
					high = right;
				}
			}
		}

		void PushMatrix(GLint location, const Matrix4x4& matrix)
		{
			glUniformMatrix4fv(location, 1, GL_TRUE, &matrix.m00);
		}

		void PushVector(GLint location, const Vector3& vector)
		{
			glUniform3f(location, vector.x, vector.y, vector.z);
		}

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

		void SetDepthSettings(bool depthTest, DepthFunction depthFunction, bool depthWrite)
		{
			if (depthTest)
				glEnable(GL_DEPTH_TEST);
			else
				glDisable(GL_DEPTH_TEST);
			glDepthFunc(ToOpenGLDepthFunction(depthFunction));
			glDepthMask(depthWrite ? GL_TRUE : GL_FALSE);
		}

		void SetFaceCulling(CullingMode mode)
		{
			switch (mode)
			{
			case CullingMode::BackFace:
				glEnable(GL_CULL_FACE);
				glCullFace(GL_BACK);
				break;
			case CullingMode::FrontFace:
				glEnable(GL_CULL_FACE);
				glCullFace(GL_FRONT);
				break;
			case CullingMode::None:
				glDisable(GL_CULL_FACE);
				break;
			}
		}

		void PushCommonData(const RendererResourceManager::MaterialResources& materialData,
			const Matrix4x4& transform, const Matrix4x4& viewMatrix, const Matrix4x4& projectionMatrix,
			const Matrix4x4& screenMatrix,
			const Vector3& cameraPosition, const Color& ambientLight)
		{
			PushMatrix(materialData.transformLocation, transform);
			PushMatrix(materialData.modelLocation, transform);
			PushMatrix(materialData.viewLocation, viewMatrix);
			PushMatrix(materialData.projectionLocation, projectionMatrix);
			PushMatrix(materialData.screenLocation, screenMatrix);
			PushVector(materialData.worldCameraPositionLocation, cameraPosition);
			PushVector(materialData.worldAmbientLightLocation, Vector3(ambientLight.r, ambientLight.g, ambientLight.b));
		}

		void PushLightData(const RendererResourceManager::MaterialResources& materialData, const std::vector<LightSourceData>& lights)
		{
			GLsizei lightCount = static_cast<GLsizei>(std::min(lights.size(), static_cast<std::size_t>(RendererResourceManager::MaxLightSources)));
			for (GLsizei i = 0; i < lightCount; ++i)
			{
				const LightSourceData& light = lights[static_cast<std::size_t>(i)];
				const Vector3 color(light.color.r, light.color.g, light.color.b);
				PushVector(materialData.lightSourcePositionLocations[i], light.position);
				PushVector(materialData.lightSourceDirectionLocations[i], light.direction);
				PushVector(materialData.lightSourceColorLocations[i], color);
				glUniform1f(materialData.lightSourceBrightnessLocations[i], light.brightness);
				glUniform1i(materialData.lightSourceTypeLocations[i], static_cast<GLint>(light.type));
				PushVector(materialData.worldLightSourcePositionLocations[i], light.position);
				PushVector(materialData.worldLightSourceDirectionLocations[i], light.direction);
				PushVector(materialData.worldLightSourceColorLocations[i], color);
				glUniform1f(materialData.worldLightSourceBrightnessLocations[i], light.brightness);
				glUniform1i(materialData.worldLightSourceTypeLocations[i], static_cast<GLint>(light.type));
			}

			glUniform1i(materialData.lightSourceCountLocation, lightCount);
			glUniform1i(materialData.worldLightSourceCountLocation, lightCount);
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

		glfwSetFramebufferSizeCallback(_window, FramebufferSizeCallback);
		glfwGetFramebufferSize(_window, &_framebufferWidth, &_framebufferHeight);
		glViewport(0, 0, _framebufferWidth, _framebufferHeight);
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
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
		_transparentDraws.clear();
		_viewMatrix = Camera::GetViewMatrix();
		_projectionMatrix = Camera::GetProjectionMatrix();

		glDepthMask(GL_TRUE);
		glClearColor(_ambientLight.r, _ambientLight.g, _ambientLight.b, _ambientLight.a);
		glClearDepth(depth);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	}

	void Graphics::DepthSort()
	{
		if (_transparentDraws.size() > 1)
			QuickSortTransparentDraws(_transparentDraws, 0, static_cast<std::vector<TransparentDraw>::difference_type>(_transparentDraws.size() - 1));
	}

	void Graphics::EndFrame()
	{
		if (_window != nullptr)
		{
			DepthSort();

			for (const TransparentDraw& draw : _transparentDraws)
				RenderMeshImmediately(draw.mesh, draw.material, draw.transform);

			_transparentDraws.clear();
			glfwSwapBuffers(_window);
		}
	}

	void Graphics::RenderMesh(const Pointer<Mesh> mesh, const Pointer<Material> material, const Matrix4x4& transform)
	{
		if (_window == nullptr)
			return;

		if (material->IsTransparent())
		{
			const Vector3 worldPosition(transform.m03, transform.m13, transform.m23);

			float cameraDepth = 0;
			if(material->_depthTestEnabled)
				cameraDepth = (_viewMatrix * worldPosition).z;

			_transparentDraws.push_back({ mesh, material, transform, cameraDepth });
			return;
		}

		RenderMeshImmediately(mesh, material, transform);
	}

	void Graphics::RenderMeshImmediately(const Pointer<Mesh>& mesh, const Pointer<Material>& material, const Matrix4x4& transform)
	{
		RendererResourceManager::MaterialResources& materialData = _rendererResources.GetMaterialResources(material);
		if (materialData.shaderProgram == 0)
			return;

		SetFaceCulling(material->_faceCullingMode);
		SetDepthSettings(material->_depthTestEnabled, material->_depthFunction, material->_depthWriteEnabled);

		glUseProgram(materialData.shaderProgram);
		PushCommonData(materialData, transform, _viewMatrix, _projectionMatrix, GetScreenMatrix(),
			Camera::GetPosition(), _ambientLight);
		PushUniformMaterialData(material, materialData.shaderProgram);
		PushLightData(materialData, Lighting::GetAllLights());

		RendererResourceManager::MeshResources& meshData = _rendererResources.GetMeshResources(mesh);
		glBindVertexArray(meshData.vertexArray);
		glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>((mesh->GetVertices().size() / 9) * 3));
	}

	void Graphics::PushUniformMaterialData(const Pointer<Material>& material, unsigned int shaderProgram)
	{
		GLint maxTextureUnits = 0;
		glGetIntegerv(GL_MAX_TEXTURE_IMAGE_UNITS, &maxTextureUnits);
		GLint nextTextureUnit = 0;
		const auto& samplerUniforms = _rendererResources.GetMaterialResources(material).sampler2DUniforms;
		const bool hasUnassignedSampler = std::any_of(samplerUniforms.begin(), samplerUniforms.end(), [&material](const auto& sampler)
		{
			return material->_uniforms.find(sampler.name) == material->_uniforms.end();
		});
		if (hasUnassignedSampler && maxTextureUnits > 0)
		{
			glActiveTexture(GL_TEXTURE0);
			glBindTexture(GL_TEXTURE_2D, _rendererResources.GetTexture(Pointer<Texture2D>{}));
			for (const auto& sampler : samplerUniforms)
			{
				if (material->_uniforms.find(sampler.name) == material->_uniforms.end())
					glUniform1i(sampler.location, 0);
			}
			nextTextureUnit = 1;
		}
		for (const auto& [name, value] : material->_uniforms)
		{
			GLint location = glGetUniformLocation(shaderProgram, name.c_str());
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
					PushVector(location, uniformValue);
				else if constexpr (std::is_same_v<T, Vector4>)
					glUniform4f(location, uniformValue.x, uniformValue.y, uniformValue.z, uniformValue.w);
				else if constexpr (std::is_same_v<T, Color>)
					glUniform4f(location, uniformValue.r, uniformValue.g, uniformValue.b, uniformValue.a);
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
