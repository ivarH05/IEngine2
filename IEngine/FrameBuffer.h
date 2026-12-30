#pragma once

namespace IEngine
{
	class FrameBuffer
	{
	public:
		FrameBuffer() = default;
		~FrameBuffer();

		FrameBuffer(const FrameBuffer&) = delete;
		FrameBuffer& operator=(const FrameBuffer&) = delete;

		bool Resize(int width, int height);
		void Bind() const;
		void BlitToScreen(int screenWidth, int screenHeight) const;
		void Release();

		unsigned int GetColorTexture() const { return _colorTexture; }

	private:
		unsigned int _frameBuffer = 0;
		unsigned int _colorTexture = 0;
		unsigned int _depthBuffer = 0;
		int _width = 0;
		int _height = 0;
	};
}
