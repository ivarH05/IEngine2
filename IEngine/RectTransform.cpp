#include "RectTransform.h"

namespace IEngine
{
	RectTransform::RectTransform()
		: RectTransform(100.0f, 100.0f)
	{ }

	RectTransform::RectTransform(float width, float height)
		: _size(width, height)
	{ }

	float RectTransform::GetWidth() const
	{
		return _size.x;
	}

	void RectTransform::SetWidth(float value)
	{
		_size.x = value;
	}

	float RectTransform::GetHeight() const
	{
		return _size.y;
	}

	void RectTransform::SetHeight(float value)
	{
		_size.y = value;
	}

	Vector2 RectTransform::GetSize() const
	{
		return _size;
	}

	void RectTransform::SetSize(const Vector2& value)
	{
		_size = value;
	}

	Matrix4x4 RectTransform::GetRenderMatrix()
	{
		return GetMatrix() * Matrix4x4::TRS(
			Vector3::Zero(), Quaternion(1.0f, 0.0f, 0.0f, 0.0f), Vector3(_size.x, _size.y, 1.0f));
	}

	Rect RectTransform::GetRect()
	{
		Vector3 localPosition = GetLocalPosition();
		return Rect(
			localPosition.x - _size.x * 0.5f,
			localPosition.y - _size.y * 0.5f,
			_size.x,
			_size.y
		);
	}
}
