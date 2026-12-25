#include "UIEventSystem.h"
#include "Input.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace IEngine
{
	std::vector<UIElement*> UIEventSystem::_elements;
	std::vector<UIElement*> UIEventSystem::_hoveredElements;

	void UIEventSystem::Register(Pointer<UIElement> element)
	{
		if (element == nullptr)
			throw std::invalid_argument("Cannot register a null UI element");

		if (std::find(_elements.begin(), _elements.end(), element.Get()) == _elements.end())
			_elements.push_back(element.Get());
	}

	void UIEventSystem::Unregister(Pointer<UIElement> element)
	{
		if (element == nullptr)
			throw std::invalid_argument("Cannot unregister a null UI element");

		auto it = std::find(_elements.begin(), _elements.end(), element.Get());
		if (it != _elements.end())
			_elements.erase(it);

		auto hovered = std::find(_hoveredElements.begin(), _hoveredElements.end(), element.Get());
		if (hovered != _hoveredElements.end())
			_hoveredElements.erase(hovered);
	}

	void UIEventSystem::Tick()
	{
		const Vector2 mousePosition = Input::GetMousePosition();
		const bool clicked = Input::GetMouseButtonDown(0);
		std::vector<Pointer<UIElement>> elements;
		elements.reserve(_elements.size());
		for (UIElement* element : _elements)
			elements.emplace_back(element);

		for (const Pointer<UIElement>& element : elements)
		{
			if (element == nullptr || std::find(_elements.begin(), _elements.end(), element.Get()) == _elements.end())
				continue;

			bool isHovered = false;
			if (element->IsEnabled() && element->transform != nullptr && element->transform->IsActive())
			{
				Pointer<RectTransform> transform = element->GetRectTransform();
				if (transform == nullptr)
					throw std::logic_error("UI element requires a RectTransform");

				const Rect localRect = transform->GetRect();
				const Matrix4x4 matrix = transform->GetMatrix();
				const Vector3 scale = transform->GetLossyScale();
				const float width = std::abs(localRect.width * scale.x);
				const float height = std::abs(localRect.height * scale.y);
				const Rect bounds(matrix.m03 - width * 0.5f, matrix.m13 - height * 0.5f, width, height);
				isHovered = bounds.Overlaps(mousePosition);
			}

			auto hovered = std::find(_hoveredElements.begin(), _hoveredElements.end(), element.Get());
			if (isHovered && hovered == _hoveredElements.end())
			{
				_hoveredElements.push_back(element.Get());
				element->OnMouseEnter();
			}
			else if (!isHovered && hovered != _hoveredElements.end())
			{
				_hoveredElements.erase(hovered);
				element->OnMouseExit();
			}

			if (isHovered && clicked && element != nullptr &&
				std::find(_elements.begin(), _elements.end(), element.Get()) != _elements.end() &&
				element->IsEnabled() && element->transform != nullptr && element->transform->IsActive())
				element->OnClick();
		}
	}
}
