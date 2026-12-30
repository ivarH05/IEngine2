#include "FrameBuffer.h"
#include <glad/glad.h>
#include <iostream>

namespace IEngine
{
	FrameBuffer::~FrameBuffer()
	{
		Release();
	}

	bool FrameBuffer::Resize(int width, int height)
	{
		if (width <= 0 || height <= 0)
			return false;

		if (_frameBuffer != 0 && width == _width && height == _height)
			return true;

		Release();

		glGenFramebuffers(1, &_frameBuffer);
		glBindFramebuffer(GL_FRAMEBUFFER, _frameBuffer);

		glGenTextures(1, &_colorTexture);
		glBindTexture(GL_TEXTURE_2D, _colorTexture);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		glBindTexture(GL_TEXTURE_2D, 0);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, _colorTexture, 0);

		glGenRenderbuffers(1, &_depthBuffer);
		glBindRenderbuffer(GL_RENDERBUFFER, _depthBuffer);
		glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, width, height);
		glBindRenderbuffer(GL_RENDERBUFFER, 0);
		glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, _depthBuffer);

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
		return true;
	}

	void FrameBuffer::Bind() const
	{
		glBindFramebuffer(GL_FRAMEBUFFER, _frameBuffer);
	}

	void FrameBuffer::BlitToScreen(int screenWidth, int screenHeight) const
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
		if (_colorTexture != 0)
			glDeleteTextures(1, &_colorTexture);
		if (_depthBuffer != 0)
			glDeleteRenderbuffers(1, &_depthBuffer);

		_frameBuffer = 0;
		_colorTexture = 0;
		_depthBuffer = 0;
		_width = 0;
		_height = 0;
	}
}
