#pragma once
#include "Material.h"
#include <string>

namespace IEngine
{
	class PostProcessingEffect : public Material
	{
	public:
		explicit PostProcessingEffect(std::string fragmentPath);
	};
}
