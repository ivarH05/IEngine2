#include "MeshDrawer.h"
#include <glad/glad.h>
#include <array>
#include <utility>
#include <vector>
#include "Camera.h"
#include "Graphics.h"
#include "LightingDataUploader.h"
#include "Material.h"
#include "MaterialDataUploader.h"
#include "Matrix4x4.h"
#include "Mesh.h"
#include "PostProcessor.h"
#include "RendererResourceManager.h"

namespace IEngine
{
	namespace
	{
		struct QueuedDraw
		{
			Pointer<Mesh> mesh;
			Pointer<Material> material;
			Matrix4x4 transform;
			float cameraDepth;
		};
		std::array<std::vector<QueuedDraw>, static_cast<std::size_t>(RenderStage::Count)> _stageQueues;
		int _screenWidth = 1;
		int _screenHeight = 1;
		Matrix4x4 _viewMatrix = Matrix4x4::Identity();
		Matrix4x4 _projectionMatrix = Matrix4x4::Identity();

		Matrix4x4 GetScreenMatrix()
		{
			if (_screenWidth <= 0 || _screenHeight <= 0)
				return Matrix4x4::Identity();

			return Matrix4x4(
				2.0f / _screenWidth, 0.0f, 0.0f, -1.0f,
				0.0f, 2.0f / _screenHeight, 0.0f, -1.0f,
				0.0f, 0.0f, 1.0f, 0.0f,
				0.0f, 0.0f, 0.0f, 1.0f);
		}

		void QuickSortDraws(std::vector<QueuedDraw>& draws,
			std::vector<QueuedDraw>::difference_type low,
			std::vector<QueuedDraw>::difference_type high)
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
						QuickSortDraws(draws, low, right);
					low = left;
				}
				else
				{
					if (left < high)
						QuickSortDraws(draws, left, high);
					high = right;
				}
			}
		}

	}

	void MeshDrawer::BeginFrame(int screenWidth, int screenHeight)
	{
		for (std::vector<QueuedDraw>& queue : _stageQueues)
			queue.clear();
		_screenWidth = screenWidth;
		_screenHeight = screenHeight;
		_viewMatrix = Camera::GetViewMatrix();
		_projectionMatrix = Camera::GetProjectionMatrix();
	}

	void MeshDrawer::RenderMesh(RendererResourceManager& resources, const Pointer<Mesh>& mesh,
		const Pointer<Material>& material, const Matrix4x4& transform)
	{
		const RenderStage stage = material->GetRenderStage();
		if (stage != RenderStage::Opaque)
		{
			const Vector3 worldPosition(transform.m03, transform.m13, transform.m23);

			float cameraDepth = 0;
			if (material->_depthTestEnabled)
				cameraDepth = (_viewMatrix * worldPosition).z;

			_stageQueues[static_cast<std::size_t>(stage)].push_back({ mesh, material, transform, cameraDepth });
			return;
		}

		DrawImmediately(resources, mesh, material, transform);
	}

	void MeshDrawer::DrawStage(RendererResourceManager& resources, RenderStage stage)
	{
		std::vector<QueuedDraw>& queue = _stageQueues[static_cast<std::size_t>(stage)];
		if (queue.size() > 1)
			QuickSortDraws(queue, 0, static_cast<std::vector<QueuedDraw>::difference_type>(queue.size() - 1));

		for (const QueuedDraw& draw : queue)
			DrawImmediately(resources, draw.mesh, draw.material, draw.transform);

		queue.clear();
	}

	void MeshDrawer::DrawImmediately(RendererResourceManager& resources, const Pointer<Mesh>& mesh,
		const Pointer<Material>& material, const Matrix4x4& transform)
	{
		RendererResourceManager::MaterialResources& materialData = resources.GetMaterialResources(material);
		if (materialData.shaderProgram == 0)
			return;

		Graphics::SetCullingMode(material->_faceCullingMode);
		Graphics::SetDepthTest(material->_depthTestEnabled);
		Graphics::SetDepthFunction(material->_depthFunction);
		Graphics::SetDepthWrite(material->_depthWriteEnabled);
		PostProcessor::SetSceneOutputs(materialData.shaderProgram, material->IsTransparent(),
			material->_depthTestEnabled && material->_depthWriteEnabled);

		glUseProgram(materialData.shaderProgram);
		MaterialDataUploader::PushTransformData(materialData, transform, _viewMatrix, _projectionMatrix,
			GetScreenMatrix(), Camera::GetPosition());
		MaterialDataUploader::PushUniforms(resources, material, materialData.shaderProgram);
		LightingDataUploader::PushLightData(materialData);

		RendererResourceManager::MeshResources& meshData = resources.GetMeshResources(mesh);
		glBindVertexArray(meshData.vertexArray);
		glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>((mesh->GetVertices().size() / 9) * 3));
	}
}
