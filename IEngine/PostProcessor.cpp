#include "PostProcessor.h"
#include <glad/glad.h>
#include <algorithm>
#include <memory>
#include <stdexcept>
#include <vector>
#include "Camera.h"
#include "FrameBuffer.h"
#include "Graphics.h"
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
		std::vector<std::unique_ptr<FrameBuffer>> _passBuffers;
		bool _renderingToFrameBuffer = false;
		std::vector<Pointer<PostProcessingEffect>> _effects;
		GLuint _fullscreenVertexArray = 0;

		struct InputBinding
		{
			std::string name;
			GLint location;
			GLuint texture;
		};

		bool DrawPass(RendererResourceManager& resources, const Pointer<PostProcessingEffect>& effect,
			GLint maxTextureUnits, int width, int height, int targetWidth, int targetHeight,
			const FrameBuffer& source, const FrameBuffer& target,
			const std::vector<PostProcessingEffect::Input>& inputs, const FrameBuffer& original,
			const std::vector<const FrameBuffer*>& completed, const Pointer<Material>& sharedMaterial)
		{
			const auto& material = resources.GetMaterialResources(effect);
			const GLuint program = material.shaderProgram;
			if (program == 0)
				return false;

			std::vector<InputBinding> bindings;
			auto addInput = [&](const char* name, GLuint texture)
			{
				for (const auto& sampler : material.sampler2DUniforms)
					if (sampler.name == name)
						bindings.push_back({ name, sampler.location, texture });
			};
			addInput("screenTexture", source.GetTexture(FrameBuffer::Attachment::Color));
			addInput("depthTexture", _sceneBuffer.GetDepthTexture());
			for (const auto& input : FrameBuffer::SceneAttachments)
				if (input.sampler != nullptr)
					addInput(input.sampler, _sceneBuffer.GetTexture(input.attachment));
			for (const auto& input : inputs)
			{
				const FrameBuffer& inputBuffer = input.passIndex == -1 ? original : *completed.at(static_cast<std::size_t>(input.passIndex));
				if (std::any_of(bindings.begin(), bindings.end(), [&](const InputBinding& binding) { return binding.name == input.sampler; }))
					throw std::invalid_argument("Duplicate post-processing sampler: " + input.sampler);
				const std::size_t count = bindings.size();
				addInput(input.sampler.c_str(), inputBuffer.GetTexture(FrameBuffer::Attachment::Color));
				if (bindings.size() == count)
					throw std::invalid_argument("Post-processing shader is missing sampler: " + input.sampler);
			}

			if (bindings.size() > static_cast<std::size_t>(maxTextureUnits))
				throw std::runtime_error("Not enough texture units for post-processing inputs");
			std::vector<std::string> reservedSamplers;
			for (const InputBinding& binding : bindings)
				reservedSamplers.push_back(binding.name);

			glUseProgram(program);
			if (!MaterialDataUploader::PushUniforms(resources, effect, program, reservedSamplers, sharedMaterial))
				return false;
			target.Bind();
			Graphics::SetViewport(targetWidth, targetHeight);
			MaterialDataUploader::PushTransformData(material, Matrix4x4::Identity(), Camera::GetViewMatrix(),
				Camera::GetProjectionMatrix(), Matrix4x4::Identity(), Camera::GetPosition());
			LightingDataUploader::PushLightData(material);
			Graphics::PushUniform(Graphics::GetUniformLocation(program, "sceneSize"), Vector2(static_cast<float>(width), static_cast<float>(height)));
			Graphics::PushUniform(Graphics::GetUniformLocation(program, "targetSize"), Vector2(static_cast<float>(targetWidth), static_cast<float>(targetHeight)));
			float nearPlane = 0;
			float farPlane = 0;
			Camera::GetClipPlanes(nearPlane, farPlane);
			Graphics::PushUniform(Graphics::GetUniformLocation(program, "nearPlane"), nearPlane);
			Graphics::PushUniform(Graphics::GetUniformLocation(program, "farPlane"), farPlane);
			for (std::size_t i = 0; i < bindings.size(); ++i)
			{
				const GLint unit = maxTextureUnits - 1 - static_cast<GLint>(i);
				Graphics::PushTexture(bindings[i].location, unit, bindings[i].texture);
			}
			glDrawArrays(GL_TRIANGLES, 0, 6);
			for (std::size_t i = 0; i < bindings.size(); ++i)
				Graphics::BindTexture2D(maxTextureUnits - 1 - static_cast<GLint>(i), 0);
			return true;
		}

		void ApplyEffect(RendererResourceManager& resources, const Pointer<PostProcessingEffect>& effect,
			GLint maxTextureUnits, int width, int height, const FrameBuffer*& source, int& destination)
		{
			if (effect == nullptr)
				return;

			const auto& passes = effect->GetPasses();
			if (passes.empty() || passes.back().resolutionDivisor != 1)
				throw std::invalid_argument("Post-processing pass sequence must end at full resolution");
			while (_passBuffers.size() + 1 < passes.size())
				_passBuffers.push_back(std::make_unique<FrameBuffer>());
			for (std::size_t i = 0; i + 1 < passes.size(); ++i)
			{
				const int divisor = passes[i].resolutionDivisor;
				const int w = std::max(1, width / divisor + (width % divisor != 0));
				const int h = std::max(1, height / divisor + (height % divisor != 0));
				if (!_passBuffers[i]->ResizeBuffer(w, h, false, FrameBuffer::Format::HalfFloat))
					return;
			}
			std::vector<const FrameBuffer*> completed;
			const FrameBuffer* previous = source;
			for (std::size_t i = 0; i < passes.size(); ++i)
			{
				const auto& pass = passes[i];
				const int w = std::max(1, width / pass.resolutionDivisor + (width % pass.resolutionDivisor != 0));
				const int h = std::max(1, height / pass.resolutionDivisor + (height % pass.resolutionDivisor != 0));
				const FrameBuffer& target = i + 1 == passes.size() ? _postBuffers[destination] : *_passBuffers[i];
				if (!pass.material && (i != 0 || effect->GetFragmentShaderPath().empty()))
					throw std::runtime_error("Post-processing pass material was destroyed");
				const Pointer<PostProcessingEffect>& passMaterial = pass.material ? pass.material : effect;
				const Pointer<Material> sharedMaterial = pass.material ? Pointer<Material>(effect) : Pointer<Material>(nullptr);
				if (!DrawPass(resources, passMaterial, maxTextureUnits, width, height, w, h,
					*previous, target, pass.inputs, *source, completed, sharedMaterial))
				{
					Graphics::SetViewport(width, height);
					return;
				}
				completed.push_back(&target);
				previous = &target;
			}
			Graphics::SetViewport(width, height);
			source = &_postBuffers[destination];
			destination = 1 - destination;
		}

		const FrameBuffer& ApplyEffects(RendererResourceManager& resources, int width, int height)
		{
			const FrameBuffer* source = &_sceneBuffer;
			if (_effects.empty() || !_postBuffers[0].ResizeBuffer(width, height) || !_postBuffers[1].ResizeBuffer(width, height))
				return *source;

			GLint maxTextureUnits = 0;
			glGetIntegerv(GL_MAX_TEXTURE_IMAGE_UNITS, &maxTextureUnits);
			Graphics::SetBlending(false);
			Graphics::SetDepthTest(false);
			Graphics::SetCullingMode(CullingMode::None);
			glBindVertexArray(_fullscreenVertexArray);

			int destination = 0;
			for (const Pointer<PostProcessingEffect>& effect : _effects)
				ApplyEffect(resources, effect, maxTextureUnits, width, height, source, destination);

			glBindVertexArray(0);
			Graphics::SetBlending(true);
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
		_renderingToFrameBuffer = _sceneBuffer.ResizeBuffer(width, height, true);
		if (_renderingToFrameBuffer)
		{
			_sceneBuffer.SetDrawBufferCount(FrameBuffer::SceneAttachmentCount);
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

	void PostProcessor::ApplyPostProcessing(RendererResourceManager& resources, int width, int height)
	{
		if (!_renderingToFrameBuffer)
			return;

		const FrameBuffer& result = ApplyEffects(resources, width, height);
		// Later stages only write color, leaving the scene data attachments untouched.
		_sceneBuffer.SetDrawBufferCount(1);
		if (&result != &_sceneBuffer)
			result.CopyColorTo(_sceneBuffer);
		_sceneBuffer.Bind();
	}

	void PostProcessor::Present(int width, int height)
	{
		if (_renderingToFrameBuffer)
			_sceneBuffer.DisplayOnScreen(width, height);
	}

	void PostProcessor::Shutdown()
	{
		_effects.clear();
		_sceneBuffer.Release();
		for (FrameBuffer& frameBuffer : _postBuffers)
			frameBuffer.Release();
		_passBuffers.clear();
		if (_fullscreenVertexArray != 0)
		{
			glDeleteVertexArrays(1, &_fullscreenVertexArray);
			_fullscreenVertexArray = 0;
		}
	}
}
