#include "PostProcessor.h"
#include <glad/glad.h>
#include <vector>
#include "FrameBuffer.h"
#include "MaterialDataUploader.h"
#include "PostProcessingEffect.h"
#include "RendererResourceManager.h"

namespace IEngine
{
	namespace
	{
		FrameBuffer _frameBuffers[2];
		bool _renderingToFrameBuffer = false;
		std::vector<Pointer<PostProcessingEffect>> _effects;
		GLuint _fullscreenVertexArray = 0;

		void PushInt(GLint location, int value)
		{
			glUniform1i(location, value);
		}

		void ApplyEffect(RendererResourceManager& resources, const Pointer<PostProcessingEffect>& effect,
			GLint screenTextureUnit, int& source)
		{
			if (effect == nullptr)
				return;

			const GLuint program = resources.GetMaterialResources(effect).shaderProgram;
			if (program == 0)
				return;

			const int destination = 1 - source;
			_frameBuffers[destination].Bind();
			glUseProgram(program);
			MaterialDataUploader::PushUniforms(resources, effect, program);
			glActiveTexture(GL_TEXTURE0 + screenTextureUnit);
			glBindTexture(GL_TEXTURE_2D, _frameBuffers[source].GetColorTexture());
			PushInt(glGetUniformLocation(program, "screenTexture"), screenTextureUnit);
			glDrawArrays(GL_TRIANGLES, 0, 6);
			glBindTexture(GL_TEXTURE_2D, 0);
			source = destination;
		}

		const FrameBuffer& ApplyEffects(RendererResourceManager& resources, int width, int height)
		{
			int source = 0;
			if (_effects.empty() || !_frameBuffers[1].Resize(width, height))
				return _frameBuffers[source];

			glDisable(GL_BLEND);
			glDisable(GL_DEPTH_TEST);
			glDisable(GL_CULL_FACE);
			glBindVertexArray(_fullscreenVertexArray);

			GLint maxTextureUnits = 0;
			glGetIntegerv(GL_MAX_TEXTURE_IMAGE_UNITS, &maxTextureUnits);
			const GLint screenTextureUnit = maxTextureUnits - 1;

			for (const Pointer<PostProcessingEffect>& effect : _effects)
			{
				ApplyEffect(resources, effect, screenTextureUnit, source);
			}

			glBindVertexArray(0);
			glEnable(GL_BLEND);
			return _frameBuffers[source];
		}
	}

	void PostProcessor::Initialize()
	{
		glGenVertexArrays(1, &_fullscreenVertexArray);
	}

	void PostProcessor::AddEffect(const Pointer<PostProcessingEffect>& effect)
	{
		if (effect != nullptr)
			_effects.push_back(effect);
	}

	void PostProcessor::RemoveEffect(const Pointer<PostProcessingEffect>& effect)
	{
		std::vector<Pointer<PostProcessingEffect>> remaining;
		for (const Pointer<PostProcessingEffect>& current : _effects)
		{
			if (current != effect)
				remaining.push_back(current);
		}
		_effects.swap(remaining);
	}

	void PostProcessor::ClearEffects()
	{
		_effects.clear();
	}

	void PostProcessor::BeginFrame(int width, int height)
	{
		_renderingToFrameBuffer = _frameBuffers[0].Resize(width, height);
		if (_renderingToFrameBuffer)
			_frameBuffers[0].Bind();
	}

	void PostProcessor::EndFrame(RendererResourceManager& resources, int width, int height)
	{
		if (_renderingToFrameBuffer)
			ApplyEffects(resources, width, height).BlitToScreen(width, height);
	}

	void PostProcessor::Shutdown()
	{
		_effects.clear();
		for (FrameBuffer& frameBuffer : _frameBuffers)
			frameBuffer.Release();
		if (_fullscreenVertexArray != 0)
		{
			glDeleteVertexArrays(1, &_fullscreenVertexArray);
			_fullscreenVertexArray = 0;
		}
	}
}
