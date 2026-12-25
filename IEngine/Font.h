#pragma once
#include "Pointer.h"
#include "Texture2D.h"
#include <string>

namespace IEngine
{
	class Font : public Object
	{
	public:
		Pointer<Texture2D> RenderText(const std::string& text, int fontSize, int width, int height) const;
	};
}
