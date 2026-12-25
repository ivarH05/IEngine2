#pragma once
#include "UIElement.h"
#include "Sprite.h"

namespace IEngine
{
    class SpriteRenderer :
		public UIElement
    {
    private:
		Pointer<Sprite> _sprite = nullptr;
		Pointer<Material> _material = nullptr;
		Color _color = Color::White();

    protected:
        void OnAwake() override;

    public:
        void SetSprite(std::string texturePath);
        void SetSprite(Pointer<Sprite> sprite);
        Color GetColor() const;
        void SetColor(Vector3 vector);
        void SetColor(Vector4 vector);
        void SetColor(float r, float g, float b);
        void SetColor(float r, float g, float b, float a);
        void SetColor(Color color);
        void SetAlpha(float a);
    };
}
