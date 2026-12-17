#pragma once
#include "Color.h"
#include "Pointer.h"

struct GLFWwindow;

namespace IEngine
{
	class Input;
	class Material;
	struct Matrix4x4;
	class Mesh;
	class Texture2D;

	class Graphics
	{
	public:
		static bool Initialize(int width, int height, const char* title);
		static bool IsWindowOpen();
		static void PollEvents();
		static void SetAmbientLight(const Color& color);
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
		static void PushUniformMaterialData(const Pointer<Material>& material, unsigned int shaderProgram);
		static void DepthSort();
		static void RenderMeshImmediately(const Pointer<Mesh>& mesh, const Pointer<Material>& material, const Matrix4x4& transform);
	};
}

