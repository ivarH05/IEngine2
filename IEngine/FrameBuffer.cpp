#include "FrameBuffer.h"
#include <glad/glad.h>
#include <iostream>

namespace IEngine
{
	const std::array<FrameBuffer::AttachmentDescription, FrameBuffer::SceneAttachmentCount> FrameBuffer::SceneAttachments = {{
		{ Attachment::Color, nullptr, nullptr, Format::Byte, true },
		{ Attachment::BaseColor, "baseColorTexture", "sceneBaseColor", Format::HalfFloat, true },
		{ Attachment::Lighting, "lightingTexture", "sceneLighting", Format::HalfFloat, true },
		{ Attachment::WorldNormal, "worldNormalTexture", "sceneWorldNormal", Format::HalfFloat, false },
		{ Attachment::WorldPosition, "worldPositionTexture", "sceneWorldPosition", Format::Float, false },
		{ Attachment::Material, "materialTexture", "sceneMaterial", Format::HalfFloat, false }
	}};

	FrameBuffer::~FrameBuffer()
	{
		Release();
	}

	bool FrameBuffer::ResizeBuffer(int width, int height, bool sceneData, Format colorFormat)
	{
		if (width <= 0 || height <= 0)
			return false;

		if (_frameBuffer != 0 && width == _width && height == _height && sceneData == _sceneData && colorFormat == _colorFormat)
			return true;

		Release();

		glGenFramebuffers(1, &_frameBuffer);
		glBindFramebuffer(GL_FRAMEBUFFER, _frameBuffer);

		const int attachmentCount = sceneData ? SceneAttachmentCount : 1;
		std::array<GLenum, SceneAttachmentCount> drawBuffers{};
		for (int i = 0; i < attachmentCount; ++i)
		{
			glGenTextures(1, &_colorTextures[i]);
			glBindTexture(GL_TEXTURE_2D, _colorTextures[i]);
			const Format textureFormat = i == 0 ? colorFormat : SceneAttachments[i].format;
			const GLint format = textureFormat == Format::Byte ? GL_RGBA8 : textureFormat == Format::HalfFloat ? GL_RGBA16F : GL_RGBA32F;
			glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0,
				GL_RGBA, textureFormat == Format::Byte ? GL_UNSIGNED_BYTE : GL_FLOAT, nullptr);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, i == 0 ? GL_LINEAR : GL_NEAREST);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, i == 0 ? GL_LINEAR : GL_NEAREST);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
			drawBuffers[i] = GL_COLOR_ATTACHMENT0 + i;
			glFramebufferTexture2D(GL_FRAMEBUFFER, drawBuffers[i], GL_TEXTURE_2D, _colorTextures[i], 0);
		}
		glDrawBuffers(attachmentCount, drawBuffers.data());
		glBindTexture(GL_TEXTURE_2D, 0);

		glGenTextures(1, &_depthTexture);
		glBindTexture(GL_TEXTURE_2D, _depthTexture);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24, width, height, 0, GL_DEPTH_COMPONENT, GL_UNSIGNED_INT, nullptr);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		glBindTexture(GL_TEXTURE_2D, 0);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, _depthTexture, 0);

		const bool complete = glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
		if (!complete)
		{
			std::cerr << "Failed to create frame buffer of size " << width << 'x' << height << '\n';
			Release();
			return false;
		}

		_width = width;
		_height = height;
		_sceneData = sceneData;
		_colorFormat = colorFormat;
		return true;
	}

	void FrameBuffer::Bind() const
	{
		glBindFramebuffer(GL_FRAMEBUFFER, _frameBuffer);
	}

	void FrameBuffer::SetDrawBufferCount(int count) const
	{
		std::array<GLenum, SceneAttachmentCount> drawBuffers{};
		for (int i = 0; i < count; ++i)
			drawBuffers[i] = GL_COLOR_ATTACHMENT0 + i;
		Bind();
		glDrawBuffers(count, drawBuffers.data());
	}

	void FrameBuffer::CopyColorTo(const FrameBuffer& target) const
	{
		glBindFramebuffer(GL_READ_FRAMEBUFFER, _frameBuffer);
		glBindFramebuffer(GL_DRAW_FRAMEBUFFER, target._frameBuffer);
		glBlitFramebuffer(0, 0, _width, _height, 0, 0, target._width, target._height, GL_COLOR_BUFFER_BIT, GL_NEAREST);
	}

	void FrameBuffer::DisplayOnScreen(int screenWidth, int screenHeight) const
	{
		glBindFramebuffer(GL_READ_FRAMEBUFFER, _frameBuffer);
		glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
		glBlitFramebuffer(0, 0, _width, _height, 0, 0, screenWidth, screenHeight, GL_COLOR_BUFFER_BIT, GL_NEAREST);
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
	}

	void FrameBuffer::Release()
	{
		if (_frameBuffer != 0)
			glDeleteFramebuffers(1, &_frameBuffer);
		for (unsigned int texture : _colorTextures)
			if (texture != 0)
				glDeleteTextures(1, &texture);
		if (_depthTexture != 0)
			glDeleteTextures(1, &_depthTexture);

		_frameBuffer = 0;
		_colorTextures.fill(0);
		_depthTexture = 0;
		_width = 0;
		_height = 0;
		_sceneData = false;
		_colorFormat = Format::Byte;
	}
}
