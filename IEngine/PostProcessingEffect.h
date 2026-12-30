#pragma once
#include "Material.h"
#include <string>
#include <vector>

namespace IEngine
{
	class PostProcessingEffect : public Material
	{
	public:
		struct Input
		{
			std::string sampler;
			int passIndex;
		};

		struct Pass
		{
			Pointer<PostProcessingEffect> material;
			int resolutionDivisor;
			std::vector<Input> inputs;
		};

		PostProcessingEffect();
		explicit PostProcessingEffect(std::string fragmentPath);

		Pointer<PostProcessingEffect> AddPass(std::string fragmentPath, int resolutionDivisor = 1,
			std::vector<Input> inputs = {});
		const std::vector<Pass>& GetPasses() const { return _passes; }

	private:
		std::vector<Pass> _passes;
	};
}
