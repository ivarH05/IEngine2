#pragma once
#include "Color.h"
#include "Pointer.h"

struct GLFWwindow;

namespace IEngine
{
	class Input;
	class Material;
	struct Matrix4x4;
	struct Vector2;
	struct Vector3;
	struct Vector4;
	enum class DepthFunction;
	enum class CullingMode;
	class Mesh;
	class PostProcessingEffect;
	class Texture2D;

	class Graphics
	{
	public:
		static bool Initialize(int width, int height, const char* title);
		static bool IsWindowOpen();
		static void PollEvents();
		static void SetAmbientLight(const Color& color);
		static void PushUniform(int location, int value);
		static void PushUniform(int location, float value);
		static void PushUniform(int location, const Vector2& value);
		static void PushUniform(int location, const Vector3& value);
		static void PushUniform(int location, const Vector4& value);
		static void PushUniform(int location, const Color& value);
		static void PushUniform(int location, const Matrix4x4& value);
		static int GetUniformLocation(unsigned int program, const char* name);
		static void BindTexture2D(int unit, unsigned int texture);
		static void PushTexture(int location, int unit, unsigned int texture);
		static void SetDepthTest(bool enabled);
		static void SetDepthFunction(DepthFunction function);
		static void SetDepthWrite(bool enabled);
		static void SetCullingMode(CullingMode mode);
		static void SetBlending(bool enabled);
		static void SetAlphaBlending();
		static void SetViewport(int width, int height);
		static void ClearFrame(const Color& color, double depth);
		static void AddPostProcessingEffect(const Pointer<PostProcessingEffect>& effect);
		static void RemovePostProcessingEffect(const Pointer<PostProcessingEffect>& effect);
		static void ClearPostProcessingEffects();
		static void BeginFrame(double depth = 1.0);
		static void EndFrame();
		static void RenderMesh(const Pointer<Mesh> mesh, const Pointer<Material> material, const Matrix4x4& transform);
		static void Shutdown();

	private:
		friend class Input;
		friend class Material;
		friend class Mesh;
		friend class Texture2D;

		static GLFWwindow* GetWindow();
		static void ReleaseMaterial(const Pointer<Material> material);
		static void ReleaseMesh(const Pointer<Mesh> mesh);
		static void ReleaseTexture(Texture2D* texture);
	};
}

