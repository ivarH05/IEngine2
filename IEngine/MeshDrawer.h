#pragma once
#include "Pointer.h"

namespace IEngine
{
	class Material;
	struct Matrix4x4;
	class Mesh;
	class RendererResourceManager;

	class MeshDrawer
	{
	public:
		static void BeginFrame(int screenWidth, int screenHeight);
		static void RenderMesh(RendererResourceManager& resources, const Pointer<Mesh>& mesh,
			const Pointer<Material>& material, const Matrix4x4& transform);
		static void DrawTransparent(RendererResourceManager& resources);

	private:
		static void DrawImmediately(RendererResourceManager& resources, const Pointer<Mesh>& mesh,
			const Pointer<Material>& material, const Matrix4x4& transform);
	};
}
