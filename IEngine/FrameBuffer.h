#pragma once
#include <array>

namespace IEngine
{
	class FrameBuffer
	{
	public:
		enum class Attachment { Color, BaseColor, Lighting, WorldNormal, WorldPosition, Material, Count };
		enum class Format { Byte, HalfFloat, Float };
		static constexpr int SceneAttachmentCount = static_cast<int>(Attachment::Count);

		struct AttachmentDescription
		{
			Attachment attachment;
			const char* sampler;
			const char* output;
			Format format;
			bool blendable;
		};
		static const std::array<AttachmentDescription, SceneAttachmentCount> SceneAttachments;

		FrameBuffer() = default;
		~FrameBuffer();

		FrameBuffer(const FrameBuffer&) = delete;
		FrameBuffer& operator=(const FrameBuffer&) = delete;

		bool ResizeBuffer(int width, int height, bool sceneData = false, Format colorFormat = Format::Byte);
		void Bind() const;
		void SetDrawBufferCount(int count) const;
		void CopyColorTo(const FrameBuffer& target) const;
		void DisplayOnScreen(int screenWidth, int screenHeight) const;
		void Release();

		unsigned int GetTexture(Attachment attachment) const { return _colorTextures[static_cast<int>(attachment)]; }
		unsigned int GetDepthTexture() const { return _depthTexture; }

	private:
		unsigned int _frameBuffer = 0;
		std::array<unsigned int, SceneAttachmentCount> _colorTextures{};
		unsigned int _depthTexture = 0;
		int _width = 0;
		int _height = 0;
		bool _sceneData = false;
		Format _colorFormat = Format::Byte;
	};
}
