#pragma once
#include "Pointer.h"

namespace IEngine
{
	class Material;
	struct Matrix4x4;
	class Mesh;
	class RendererResourceManager;
	enum class RenderStage;

	class MeshDrawer
	{
	public:
		static void BeginFrame(int screenWidth, int screenHeight);
		static void RenderMesh(RendererResourceManager& resources, const Pointer<Mesh>& mesh,
			const Pointer<Material>& material, const Matrix4x4& transform);
		static void DrawStage(RendererResourceManager& resources, RenderStage stage);

	private:
		static void DrawImmediately(RendererResourceManager& resources, const Pointer<Mesh>& mesh,
			const Pointer<Material>& material, const Matrix4x4& transform);
	};
}
