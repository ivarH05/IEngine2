#include "Button.h"
#include <iostream>

namespace IEngine
{
	void Button::OnAwake()
	{
		_spriteRenderer = gameObject->GetComponent<SpriteRenderer>();
	}

	void Button::OnMouseEnter()
	{
		if(_hovered)
			return;

		if (_spriteRenderer == nullptr)
			return;

		_normalColor = _spriteRenderer->GetColor();
		_hovered = true;
		_spriteRenderer->SetColor(_normalColor.r * 0.75f, _normalColor.g * 0.75f, _normalColor.b * 0.75f, _normalColor.a);
	}

	void Button::OnMouseExit()
	{
		if (!_hovered)
			return;

		if (_spriteRenderer == nullptr)
			return;

		_spriteRenderer->SetColor(_normalColor);
		_hovered = false;
	}

	void Button::OnClick()
	{
		OnButtonClicked();
		onButtonClicked.Invoke();
	}
}
