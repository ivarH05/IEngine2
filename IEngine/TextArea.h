#pragma once
#include "UIElement.h"
#include "Font.h"
#include <string>

namespace IEngine
{
	class TextArea : public UIElement
	{
	private:
		std::string _text;
		int _fontSize = 24;
		Color _color = Color::White();
		Pointer<Font> _font = new Font();
		Pointer<Material> _material = nullptr;
		Pointer<Texture2D> _texture = nullptr;
		Vector2 _lastSize = Vector2::Zero();
		bool _dirty = true;

		void RebuildTexture(const Vector2& size);

	protected:
		void OnAwake() override;

	public:
		// Text is UTF-8; it wraps and is clipped to the RectTransform.
		void SetText(const std::string& text);
		const std::string& GetText() const;
		void SetFont(Pointer<Font> font);
		Pointer<Font> GetFont() const;
		void SetFontSize(int pixels);
		int GetFontSize() const;
		void SetColor(Color color);
		Color GetColor() const;
		void Update () override;
	};
}
