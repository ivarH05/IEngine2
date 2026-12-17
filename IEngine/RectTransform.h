#pragma once
#include "Transform.h"
#include "Rect.h"

namespace IEngine
{
    class RectTransform : public Transform
    {
    public:
        RectTransform();
        RectTransform(float width, float height);

        float GetWidth() const;
        void SetWidth(float value);
        float GetHeight() const;
        void SetHeight(float value);

        Vector2 GetSize() const;
        void SetSize(const Vector2& value);
        Rect GetRect();
        Matrix4x4 GetRenderMatrix() override;

    private:
        Vector2 _size = Vector2::Zero();
    };
}