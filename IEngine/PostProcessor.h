#pragma once
#include "Pointer.h"

namespace IEngine
{
	class PostProcessingEffect;
	class RendererResourceManager;

	class PostProcessor
	{
	public:
		static void Initialize();
		static void AddEffect(const Pointer<PostProcessingEffect>& effect);
		static void RemoveEffect(const Pointer<PostProcessingEffect>& effect);
		static void ClearEffects();
		static void BeginFrame(int width, int height);
		static void ClearSceneData();
		static void SetSceneOutputs(unsigned int program, bool transparent, bool writesDepth);
		static void ApplyPostProcessing(RendererResourceManager& resources, int width, int height);
		static void Present(int width, int height);
		static void Shutdown();
	};
}
