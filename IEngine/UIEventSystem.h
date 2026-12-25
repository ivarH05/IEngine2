#pragma once
#include "UIElement.h"
#include <vector>

namespace IEngine
{
	class UIEventSystem
	{
	public:
		static void Register(Pointer<UIElement> element);
		static void Unregister(Pointer<UIElement> element);

		static void Tick();

	private:
		static std::vector<UIElement*> _elements;
		static std::vector<UIElement*> _hoveredElements;
	};
}