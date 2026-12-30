#include "PostProcessingEffect.h"
#include <stdexcept>
#include <utility>

namespace IEngine
{
	PostProcessingEffect::PostProcessingEffect()
		: Material("Engine/Rendering/PostProcessingShaders/PostProcessingVertexShader.glsl", "")
	{
	}

	PostProcessingEffect::PostProcessingEffect(std::string fragmentPath)
		: Material("Engine/Rendering/PostProcessingShaders/PostProcessingVertexShader.glsl", std::move(fragmentPath))
	{
		_passes.push_back({ nullptr, 1, {} });
	}

	Pointer<PostProcessingEffect> PostProcessingEffect::AddPass(std::string fragmentPath, int resolutionDivisor,
		std::vector<Input> inputs)
	{
		Pointer<PostProcessingEffect> material = new PostProcessingEffect(std::move(fragmentPath));
		_passes.push_back({ material, resolutionDivisor, std::move(inputs) });
		return material;
	}
}
