#include "MeshDrawer.h"
#include <glad/glad.h>
#include <utility>
#include <vector>
#include "Camera.h"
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
		struct TransparentDraw
		{
			Pointer<Mesh> mesh;
			Pointer<Material> material;
			Matrix4x4 transform;
			float cameraDepth;
		};
		std::vector<TransparentDraw> _transparentDraws;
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
	}

	void MeshDrawer::BeginFrame(int screenWidth, int screenHeight)
	{
		_transparentDraws.clear();
		_screenWidth = screenWidth;
		_screenHeight = screenHeight;
		_viewMatrix = Camera::GetViewMatrix();
		_projectionMatrix = Camera::GetProjectionMatrix();
	}

	void MeshDrawer::RenderMesh(RendererResourceManager& resources, const Pointer<Mesh>& mesh,
		const Pointer<Material>& material, const Matrix4x4& transform)
	{
		if (material->IsTransparent())
		{
			const Vector3 worldPosition(transform.m03, transform.m13, transform.m23);

			float cameraDepth = 0;
			if (material->_depthTestEnabled)
				cameraDepth = (_viewMatrix * worldPosition).z;

			_transparentDraws.push_back({ mesh, material, transform, cameraDepth });
			return;
		}

		DrawImmediately(resources, mesh, material, transform);
	}

	void MeshDrawer::DrawTransparent(RendererResourceManager& resources)
	{
		if (_transparentDraws.size() > 1)
			QuickSortTransparentDraws(_transparentDraws, 0, static_cast<std::vector<TransparentDraw>::difference_type>(_transparentDraws.size() - 1));

		for (const TransparentDraw& draw : _transparentDraws)
			DrawImmediately(resources, draw.mesh, draw.material, draw.transform);

		_transparentDraws.clear();
	}

	void MeshDrawer::DrawImmediately(RendererResourceManager& resources, const Pointer<Mesh>& mesh,
		const Pointer<Material>& material, const Matrix4x4& transform)
	{
		RendererResourceManager::MaterialResources& materialData = resources.GetMaterialResources(material);
		if (materialData.shaderProgram == 0)
			return;

		SetFaceCulling(material->_faceCullingMode);
		SetDepthSettings(material->_depthTestEnabled, material->_depthFunction, material->_depthWriteEnabled);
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
