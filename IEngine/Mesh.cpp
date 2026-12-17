#include "Mesh.h"
#include "Graphics.h"

namespace IEngine
{
	void Mesh::SetVertices(const std::vector<float>& vertices)
	{
		_vertices = vertices;
		_normals.clear();
		_uvs.clear();
		Graphics::ReleaseMesh(this);
	}

	void Mesh::SetUVs(const std::vector<Vector2>& uvs)
	{
		_uvs = uvs;
		Graphics::ReleaseMesh(this);
	}

	void Mesh::RecalculateNormals()
	{
		_normals.assign(_vertices.size() / 3, Vector3::Zero());
		for (std::size_t i = 0; i + 8 < _vertices.size(); i += 9)
		{
			Vector3 first(_vertices[i], _vertices[i + 1], _vertices[i + 2]);
			Vector3 second(_vertices[i + 3], _vertices[i + 4], _vertices[i + 5]);
			Vector3 third(_vertices[i + 6], _vertices[i + 7], _vertices[i + 8]);
			Vector3 normal = (second - first).Cross(third - first).Normalized();
			std::size_t normalIndex = i / 3;
			_normals[normalIndex] = normal;
			_normals[normalIndex + 1] = normal;
			_normals[normalIndex + 2] = normal;
		}

		Graphics::ReleaseMesh(this);
	}

	void Mesh::OnDestroy()
	{
		Graphics::ReleaseMesh(this);
	}

	Pointer<Mesh> Mesh::Quad()
	{
		Pointer<Mesh> result = new Mesh();
		result->SetVertices(std::vector<float>
		{
			-0.5f, -0.5f, 0.0f,
				0.5f, -0.5f, 0.0f,
				0.5f, 0.5f, 0.0f,

				-0.5f, -0.5f, 0.0f,
				0.5f, 0.5f, 0.0f,
				-0.5f, 0.5f, 0.0f
		});
		result->SetUVs(std::vector<Vector2>
		{
			{ 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f },
			{ 0.0f, 0.0f }, { 1.0f, 1.0f }, { 0.0f, 1.0f }
		});
		result->RecalculateNormals();
		return result;
	}

	Pointer<Mesh> Mesh::Cube()
	{
		Pointer<Mesh> result = new Mesh();
		result->SetVertices(std::vector<float>
		{
			// Top
				/*1*/ -0.5f, 0.5f, -0.5f, /*2*/ -0.5f, 0.5f, 0.5f, /*3*/ 0.5f, 0.5f, -0.5f,
				/*1*/ -0.5f, 0.5f, 0.5f, /*2*/ 0.5f, 0.5f, 0.5f, /*3*/ 0.5f, 0.5f, -0.5f,

			// Bottom
				/*1*/ 0.5f, -0.5f, -0.5f, /*2*/ 0.5f, -0.5f, 0.5f, /*3*/ -0.5f, -0.5f, -0.5f,
				/*1*/ 0.5f, -0.5f, 0.5f, /*2*/ -0.5f, -0.5f, 0.5f, /*3*/ -0.5f, -0.5f, -0.5f,

			// Front
				/*1*/ -0.5f, -0.5f, -0.5f, /*2*/ -0.5f, 0.5f, -0.5f, /*3*/ 0.5f, -0.5f, -0.5f,
				/*1*/ -0.5f, 0.5f, -0.5f, /*2*/ 0.5f, 0.5f, -0.5f, /*3*/ 0.5f, -0.5f, -0.5f,

			// Back
				/*1*/ 0.5f, -0.5f, 0.5f, /*2*/ 0.5f, 0.5f, 0.5f, /*3*/ -0.5f, -0.5f, 0.5f,
				/*1*/ 0.5f, 0.5f, 0.5f, /*2*/ -0.5f, 0.5f, 0.5f, /*3*/ -0.5f, -0.5f, 0.5f,

			// Left
				/*1*/ -0.5f, -0.5f, 0.5f, /*2*/ -0.5f, 0.5f, 0.5f, /*3*/ -0.5f, -0.5f, -0.5f,
				/*1*/ -0.5f, 0.5f, 0.5f, /*2*/ -0.5f, 0.5f, -0.5f, /*3*/ -0.5f, -0.5f, -0.5f,

			// Right
				/*1*/ 0.5f, -0.5f, -0.5f, /*2*/ 0.5f, 0.5f, -0.5f, /*3*/ 0.5f, -0.5f, 0.5f,
				/*1*/ 0.5f, 0.5f, -0.5f, /*2*/ 0.5f, 0.5f, 0.5f, /*3*/ 0.5f, -0.5f, 0.5f,
		});

		const std::vector<Vector2> uvs
		{
			{ 0.0f, 0.0f },{ 0.0f, 1.0f },{ 1.0f, 0.0f },
			{ 0.0f, 1.0f },{ 1.0f, 1.0f },{ 1.0f, 0.0f },

			{ 0.0f, 0.0f },{ 0.0f, 1.0f },{ 1.0f, 0.0f },
			{ 0.0f, 1.0f },{ 1.0f, 1.0f },{ 1.0f, 0.0f },

			{ 0.0f, 0.0f },{ 0.0f, 1.0f },{ 1.0f, 0.0f },
			{ 0.0f, 1.0f },{ 1.0f, 1.0f },{ 1.0f, 0.0f },

			{ 0.0f, 0.0f },{ 0.0f, 1.0f },{ 1.0f, 0.0f },
			{ 0.0f, 1.0f },{ 1.0f, 1.0f },{ 1.0f, 0.0f },

			{ 0.0f, 0.0f },{ 0.0f, 1.0f },{ 1.0f, 0.0f },
			{ 0.0f, 1.0f },{ 1.0f, 1.0f },{ 1.0f, 0.0f },

			{ 0.0f, 0.0f },{ 0.0f, 1.0f },{ 1.0f, 0.0f },
			{ 0.0f, 1.0f },{ 1.0f, 1.0f },{ 1.0f, 0.0f },
		};
		result->SetUVs(uvs);
		result->RecalculateNormals();
		return result;
	}
}