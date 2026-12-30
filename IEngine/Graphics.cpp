#include "Graphics.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "LightingDataUploader.h"
#include "Material.h"
#include "Matrix4x4.h"
#include "Mesh.h"
#include "MeshDrawer.h"
#include "PostProcessor.h"
#include "RendererResourceManager.h"

namespace IEngine
{
	namespace
	{
		GLFWwindow* _window = nullptr;
		bool _glfwInitialized = false;
		int _framebufferWidth = 1;
		int _framebufferHeight = 1;
		RendererResourceManager _rendererResources;

		void FramebufferSizeCallback(GLFWwindow*, int width, int height)
		{
			_framebufferWidth = width;
			_framebufferHeight = height;
			Graphics::SetViewport(width, height);
		}
	}

	bool Graphics::Initialize(int width, int height, const char* title)
	{
		if (_window != nullptr)
			return true;

		if (glfwInit() != GLFW_TRUE)
			return false;

		_glfwInitialized = true;
		_window = glfwCreateWindow(width, height, title, nullptr, nullptr);

		glfwMakeContextCurrent(_window);
		if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
			return false;

		glfwSetFramebufferSizeCallback(_window, FramebufferSizeCallback);
		glfwGetFramebufferSize(_window, &_framebufferWidth, &_framebufferHeight);

		SetViewport(_framebufferWidth, _framebufferHeight);
		PostProcessor::Initialize();
		SetBlending(true);
		SetAlphaBlending();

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
		LightingDataUploader::SetAmbientLight(color);
	}

	void Graphics::PushUniform(int location, int value) { glUniform1i(location, value); }
	void Graphics::PushUniform(int location, float value) { glUniform1f(location, value); }
	void Graphics::PushUniform(int location, const Vector2& value) { glUniform2f(location, value.x, value.y); }
	void Graphics::PushUniform(int location, const Vector3& value) { glUniform3f(location, value.x, value.y, value.z); }
	void Graphics::PushUniform(int location, const Vector4& value) { glUniform4f(location, value.x, value.y, value.z, value.w); }
	void Graphics::PushUniform(int location, const Color& value) { glUniform4f(location, value.r, value.g, value.b, value.a); }
	void Graphics::PushUniform(int location, const Matrix4x4& value) { glUniformMatrix4fv(location, 1, GL_TRUE, &value.m00); }

	int Graphics::GetUniformLocation(unsigned int program, const char* name)
	{
		return glGetUniformLocation(program, name);
	}

	void Graphics::BindTexture2D(int unit, unsigned int texture)
	{
		glActiveTexture(GL_TEXTURE0 + unit);
		glBindTexture(GL_TEXTURE_2D, texture);
	}

	void Graphics::PushTexture(int location, int unit, unsigned int texture)
	{
		BindTexture2D(unit, texture);
		PushUniform(location, unit);
	}

	void Graphics::SetDepthTest(bool enabled)
	{
		if (enabled) glEnable(GL_DEPTH_TEST);
		else glDisable(GL_DEPTH_TEST);
	}

	void Graphics::SetDepthFunction(DepthFunction function)
	{
		GLenum value = GL_LESS;
		switch (function)
		{
		case DepthFunction::Never: value = GL_NEVER; break;
		case DepthFunction::Less: value = GL_LESS; break;
		case DepthFunction::Equal: value = GL_EQUAL; break;
		case DepthFunction::LessOrEqual: value = GL_LEQUAL; break;
		case DepthFunction::Greater: value = GL_GREATER; break;
		case DepthFunction::NotEqual: value = GL_NOTEQUAL; break;
		case DepthFunction::GreaterOrEqual: value = GL_GEQUAL; break;
		case DepthFunction::Always: value = GL_ALWAYS; break;
		}
		glDepthFunc(value);
	}

	void Graphics::SetDepthWrite(bool enabled) { glDepthMask(enabled ? GL_TRUE : GL_FALSE); }

	void Graphics::SetCullingMode(CullingMode mode)
	{
		switch (mode)
		{
		case CullingMode::BackFace: glEnable(GL_CULL_FACE); glCullFace(GL_BACK); break;
		case CullingMode::FrontFace: glEnable(GL_CULL_FACE); glCullFace(GL_FRONT); break;
		case CullingMode::None: glDisable(GL_CULL_FACE); break;
		}
	}

	void Graphics::SetBlending(bool enabled)
	{
		if (enabled) glEnable(GL_BLEND);
		else glDisable(GL_BLEND);
	}

	void Graphics::SetAlphaBlending() { glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); }
	void Graphics::SetViewport(int width, int height) { glViewport(0, 0, width, height); }

	void Graphics::ClearFrame(const Color& color, double depth)
	{
		SetDepthWrite(true);
		glClearColor(color.r, color.g, color.b, color.a);
		glClearDepth(depth);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	}

	void Graphics::AddPostProcessingEffect(const Pointer<PostProcessingEffect>& effect)
	{
		PostProcessor::AddEffect(effect);
	}

	void Graphics::RemovePostProcessingEffect(const Pointer<PostProcessingEffect>& effect)
	{
		PostProcessor::RemoveEffect(effect);
	}

	void Graphics::ClearPostProcessingEffects()
	{
		PostProcessor::ClearEffects();
	}

	void Graphics::BeginFrame(double depth)
	{
		MeshDrawer::BeginFrame(_framebufferWidth, _framebufferHeight);
		PostProcessor::BeginFrame(_framebufferWidth, _framebufferHeight);

		ClearFrame(LightingDataUploader::GetAmbientLight(), depth);
		PostProcessor::ClearSceneData();
	}

	void Graphics::EndFrame()
	{
		if (_window != nullptr)
		{
			MeshDrawer::DrawStage(_rendererResources, RenderStage::AfterOpaque);
			MeshDrawer::DrawStage(_rendererResources, RenderStage::Transparent);
			MeshDrawer::DrawStage(_rendererResources, RenderStage::AfterTransparent);
			PostProcessor::ApplyPostProcessing(_rendererResources, _framebufferWidth, _framebufferHeight);
			MeshDrawer::DrawStage(_rendererResources, RenderStage::AfterPostProcessing);
			PostProcessor::Present(_framebufferWidth, _framebufferHeight);
			glfwSwapBuffers(_window);
		}
	}

	void Graphics::RenderMesh(const Pointer<Mesh> mesh, const Pointer<Material> material, const Matrix4x4& transform)
	{
		if (_window == nullptr)
			return;

		MeshDrawer::RenderMesh(_rendererResources, mesh, material, transform);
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
			PostProcessor::Shutdown();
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
