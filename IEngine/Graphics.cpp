#include "Graphics.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "LightingDataUploader.h"
#include "Material.h"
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
			glViewport(0, 0, width, height);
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

		glViewport(0, 0, _framebufferWidth, _framebufferHeight);
		PostProcessor::Initialize();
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
		LightingDataUploader::SetAmbientLight(color);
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

		const Color& ambientLight = LightingDataUploader::GetAmbientLight();
		glDepthMask(GL_TRUE);
		glClearColor(ambientLight.r, ambientLight.g, ambientLight.b, ambientLight.a);
		glClearDepth(depth);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		PostProcessor::ClearSceneData();
	}

	void Graphics::EndFrame()
	{
		if (_window != nullptr)
		{
			MeshDrawer::DrawTransparent(_rendererResources);
			PostProcessor::EndFrame(_rendererResources, _framebufferWidth, _framebufferHeight);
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
