#include "TextArea.h"
#include <climits>
#include <stdexcept>

namespace IEngine
{
	void TextArea::OnAwake()
	{
		_material = new Material();
		_material->SetShaderFiles(
			"Engine/Rendering/Shaders/SpriteVertexShader.glsl",
			"Engine/Rendering/Shaders/SpriteFragmentShader.glsl");
		_material->SetUniform("materialData.albedo", _color);
		_material->SetDepthWriteEnabled(false);
		_material->SetDepthTestEnabled(false);
		_material->SetTransparency(true);
		_material->SetRenderStage(RenderStage::AfterPostProcessing);
		_meshRenderer->SetMaterial(_material);
	}

	void TextArea::SetText(const std::string& text)
	{
		if (_text == text)
			return;
		_text = text;
		_dirty = true;
	}

	const std::string& TextArea::GetText() const { return _text; }

	void TextArea::SetFont(Pointer<Font> font)
	{
		if (!font)
			return;
		if (_font == font)
			return;
		_font = font;
		_dirty = true;
	}

	Pointer<Font> TextArea::GetFont() const { return _font; }

	void TextArea::SetFontSize(int pixels)
	{
		if (pixels <= 0)
			return;
		if (_fontSize == pixels)
			return;
		_fontSize = pixels;
		_dirty = true;
	}

	int TextArea::GetFontSize() const { return _fontSize; }

	void TextArea::SetColor(Color color)
	{
		_color = color;
		if (_material)
			_material->SetUniform("materialData.albedo", _color);
	}

	Color TextArea::GetColor() const { return _color; }

	void TextArea::Update()
	{
		if (!_dirty)
			return;

		const Vector2 size = GetRectTransform()->GetSize();
		RebuildTexture(size);
		_lastSize = size;
		_dirty = false;
	}

	void TextArea::RebuildTexture(const Vector2& size)
	{
		_meshRenderer->SetMesh(nullptr);
		if (_text.empty())
			return;
		if (!_font)
			return;
		if (size.x <= 0 || size.y <= 0)
			return;

		int width = static_cast<int>(size.x);
		int height = static_cast<int>(size.y);

		Pointer<Texture2D> texture = _font->RenderText(_text, _fontSize, width, height);
		if (!texture)
			return;

		_texture = texture;
		_material->SetUniform("materialData.baseColor", _texture);
		_meshRenderer->SetMesh(Mesh::Quad());
	}
}
