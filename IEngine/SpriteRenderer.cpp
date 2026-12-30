#include "SpriteRenderer.h"

namespace IEngine
{
	void SpriteRenderer::OnAwake()
	{
		Pointer<Mesh> quad = Mesh::Quad();
		_meshRenderer->SetMesh(quad);

		_material = new Material();
		_material->SetShaderFiles(
			"Engine/Rendering/Shaders/SpriteVertexShader.glsl",
			"Engine/Rendering/Shaders/SpriteFragmentShader.glsl");

		_material->SetUniform("materialData.albedo", Color::White());
		_material->SetDepthWriteEnabled(false);
		_material->SetDepthTestEnabled(false);
		_material->SetTransparency(true);
		_material->SetRenderStage(RenderStage::AfterPostProcessing);
		_meshRenderer->SetMaterial(_material);
	}

	void SpriteRenderer::SetSprite(std::string texturePath)
	{
		Pointer<Sprite> sprite = new Sprite();
		sprite->Load(texturePath);
		SetSprite(sprite);
	}

	void SpriteRenderer::SetSprite(Pointer<Sprite> sprite)
	{
		_material->SetUniform("materialData.baseColor", sprite.Get());
	}

	Color SpriteRenderer::GetColor() const
	{
		return _color;
	}

	void SpriteRenderer::SetColor(Vector3 vector)
	{
		SetColor(Color(vector));
	}

	void SpriteRenderer::SetColor(Vector4 vector)
	{
		SetColor(Color(vector));
	}

	void SpriteRenderer::SetColor(float r, float g, float b)
	{
		SetColor(Color(r, g, b));
	}

	void SpriteRenderer::SetColor(float r, float g, float b, float a)
	{
		SetColor(Color(r, g, b, a));
	}

	void SpriteRenderer::SetColor(Color color)
	{
		_color = color;
		_material->SetUniform("materialData.albedo", _color);
	}

	void SpriteRenderer::SetAlpha(float a)
	{
		SetColor(Color(_color.r, _color.g, _color.b, a));
	}
}
