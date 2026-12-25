#pragma once
#include "UIElement.h"
#include "SpriteRenderer.h"
#include "Event.h"

namespace IEngine
{
	class Button :
		public UIElement
	{
	private:
		Pointer<SpriteRenderer> _spriteRenderer = nullptr;
		Color _normalColor = Color::White();
		bool _hovered = false;

	protected:
		void OnAwake() override;
		virtual void OnButtonClicked() {}

	public:
		Event<> onButtonClicked;

		void OnMouseEnter() override;
		void OnMouseExit() override;
		void OnClick() override;
	};
}