#include "PostProcessor.h"
#include <glad/glad.h>
#include <iostream>
#include <vector>
#include "Camera.h"
#include "FrameBuffer.h"
#include "LightingDataUploader.h"
#include "MaterialDataUploader.h"
#include "PostProcessingEffect.h"
#include "RendererResourceManager.h"

namespace IEngine
{
	namespace
	{
		FrameBuffer _sceneBuffer;
		FrameBuffer _postBuffers[2];
		bool _renderingToFrameBuffer = false;
		std::vector<Pointer<PostProcessingEffect>> _effects;
		GLuint _fullscreenVertexArray = 0;

		struct InputBinding
		{
			std::string name;
			GLint location;
			GLuint texture;
		};

		void ApplyEffect(RendererResourceManager& resources, const Pointer<PostProcessingEffect>& effect,
			GLint maxTextureUnits, int width, int height, const FrameBuffer*& source, int& destination)
		{
			if (effect == nullptr)
				return;

			const auto& material = resources.GetMaterialResources(effect);
			const GLuint program = material.shaderProgram;
			if (program == 0)
				return;

			std::vector<InputBinding> bindings;
			auto addInput = [&](const char* name, GLuint texture)
			{
				for (const auto& sampler : material.sampler2DUniforms)
					if (sampler.name == name)
						bindings.push_back({ name, sampler.location, texture });
			};
			addInput("screenTexture", source->GetTexture(FrameBuffer::Attachment::Color));
			addInput("depthTexture", _sceneBuffer.GetDepthTexture());
			for (const auto& input : FrameBuffer::SceneAttachments)
				if (input.sampler != nullptr)
					addInput(input.sampler, _sceneBuffer.GetTexture(input.attachment));

			if (bindings.size() > static_cast<std::size_t>(maxTextureUnits))
			{
				std::cerr << "Not enough texture units for post-processing inputs\n";
				return;
			}
			std::vector<std::string> reservedSamplers;
			for (const InputBinding& binding : bindings)
				reservedSamplers.push_back(binding.name);

			_postBuffers[destination].Bind();
			glUseProgram(program);
			if (!MaterialDataUploader::PushUniforms(resources, effect, program, reservedSamplers))
				return;
			MaterialDataUploader::PushTransformData(material, Matrix4x4::Identity(), Camera::GetViewMatrix(),
				Camera::GetProjectionMatrix(), Matrix4x4::Identity(), Camera::GetPosition());
			LightingDataUploader::PushLightData(material);
			glUniform2f(glGetUniformLocation(program, "sceneSize"), static_cast<float>(width), static_cast<float>(height));
			float nearPlane = 0;
			float farPlane = 0;
			Camera::GetClipPlanes(nearPlane, farPlane);
			glUniform1f(glGetUniformLocation(program, "nearPlane"), nearPlane);
			glUniform1f(glGetUniformLocation(program, "farPlane"), farPlane);
			for (std::size_t i = 0; i < bindings.size(); ++i)
			{
				const GLint unit = maxTextureUnits - 1 - static_cast<GLint>(i);
				glActiveTexture(GL_TEXTURE0 + unit);
				glBindTexture(GL_TEXTURE_2D, bindings[i].texture);
				glUniform1i(bindings[i].location, unit);
			}
			glDrawArrays(GL_TRIANGLES, 0, 6);
			for (std::size_t i = 0; i < bindings.size(); ++i)
			{
				glActiveTexture(GL_TEXTURE0 + maxTextureUnits - 1 - static_cast<GLint>(i));
				glBindTexture(GL_TEXTURE_2D, 0);
			}
			source = &_postBuffers[destination];
			destination = 1 - destination;
		}

		const FrameBuffer& ApplyEffects(RendererResourceManager& resources, int width, int height)
		{
			const FrameBuffer* source = &_sceneBuffer;
			if (_effects.empty() || !_postBuffers[0].Resize(width, height) || !_postBuffers[1].Resize(width, height))
				return *source;

			GLint maxTextureUnits = 0;
			glGetIntegerv(GL_MAX_TEXTURE_IMAGE_UNITS, &maxTextureUnits);
			glDisable(GL_BLEND);
			glDisable(GL_DEPTH_TEST);
			glDisable(GL_CULL_FACE);
			glBindVertexArray(_fullscreenVertexArray);

			int destination = 0;
			for (const Pointer<PostProcessingEffect>& effect : _effects)
				ApplyEffect(resources, effect, maxTextureUnits, width, height, source, destination);

			glBindVertexArray(0);
			glEnable(GL_BLEND);
			return *source;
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
		_renderingToFrameBuffer = _sceneBuffer.Resize(width, height, true);
		if (_renderingToFrameBuffer)
		{
			_sceneBuffer.Bind();
			for (int i = 1; i < FrameBuffer::SceneAttachmentCount; ++i)
			{
				glColorMaski(i, GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
				glDisablei(GL_BLEND, i);
			}
		}
	}

	void PostProcessor::ClearSceneData()
	{
		if (!_renderingToFrameBuffer)
			return;
		const GLfloat empty[] = { 0, 0, 0, 0 };
		for (int i = 1; i < FrameBuffer::SceneAttachmentCount; ++i)
			glClearBufferfv(GL_COLOR, i, empty);
	}

	void PostProcessor::SetSceneOutputs(unsigned int program, bool transparent, bool writesDepth)
	{
		if (!_renderingToFrameBuffer)
			return;
		for (const auto& input : FrameBuffer::SceneAttachments)
		{
			if (input.output == nullptr)
				continue;
			const int index = static_cast<int>(input.attachment);
			const GLboolean enabled = (!transparent || input.blendable || writesDepth)
				&& glGetFragDataLocation(program, input.output) == index;
			glColorMaski(index, enabled, enabled, enabled, enabled);
			if (transparent && input.blendable)
				glEnablei(GL_BLEND, index);
			else
				glDisablei(GL_BLEND, index);
		}
	}

	void PostProcessor::EndFrame(RendererResourceManager& resources, int width, int height)
	{
		if (_renderingToFrameBuffer)
			ApplyEffects(resources, width, height).BlitToScreen(width, height);
	}

	void PostProcessor::Shutdown()
	{
		_effects.clear();
		_sceneBuffer.Release();
		for (FrameBuffer& frameBuffer : _postBuffers)
			frameBuffer.Release();
		if (_fullscreenVertexArray != 0)
		{
			glDeleteVertexArrays(1, &_fullscreenVertexArray);
			_fullscreenVertexArray = 0;
		}
	}
}
