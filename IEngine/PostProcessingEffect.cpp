#include "PostProcessingEffect.h"
#include <utility>

namespace IEngine
{
	PostProcessingEffect::PostProcessingEffect(std::string fragmentPath)
		: Material("Engine/Rendering/PostProcessingShaders/PostProcessingVertexShader.glsl", std::move(fragmentPath))
	{
	}
}
