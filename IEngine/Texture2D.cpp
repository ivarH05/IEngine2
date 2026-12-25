#include "Texture2D.h"
#include "FileManager.h"
#include "Graphics.h"
#include <iostream>
#include <limits>
#include <objbase.h>
#include <stdexcept>
#include <utility>
#include <wincodec.h>
#include <wrl/client.h>

#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "windowscodecs.lib")

namespace IEngine
{
	// Full disclosure
	// See Load() for more info, this too was written by ChatGPT. please dont murder me
	namespace
	{
		class ComInitialization
		{
			HRESULT _result;
			bool _shouldUninitialize;

		public:
			ComInitialization()
				: _result(CoInitializeEx(nullptr, COINIT_MULTITHREADED)), _shouldUninitialize(SUCCEEDED(_result))
			{}

			~ComInitialization()
			{
				if (_shouldUninitialize)
					CoUninitialize();
			}

			bool IsUsable() const
			{
				return SUCCEEDED(_result) || _result == RPC_E_CHANGED_MODE;
			}
		};
	}

	Texture2D::Texture2D(std::string texturePath)
	{
		Load(texturePath);
	}

	Texture2D::Texture2D(std::uint32_t width, std::uint32_t height, const std::vector<std::uint8_t>& pixels)
	{
		const std::uint64_t pixelCount = static_cast<std::uint64_t>(width) * height;
		if (width == 0 || height == 0 || pixels.size() % 4 != 0 || pixels.size() / 4 != pixelCount)
			throw std::invalid_argument("Invalid RGBA texture dimensions or pixel data");
		_width = width;
		_height = height;
		_pixelData = pixels;
	}

	// Full disclosure, this method has been written by Chat GPT. 
	// It was recommended to use https://github.com/nothings/stb, but I
	// am attempting to write as much as possible myself. 

	// I wanted to base my approach on the githup repo's solution, but that file is 3000 lines long, 
	// so yeah... no. 
	bool Texture2D::Load(std::string texturePath)
	{
		std::vector<std::uint8_t> fileData = FileManager::ReadBinaryFile(texturePath);
		if (fileData.empty() || fileData.size() > (std::numeric_limits<DWORD>::max)())
		{
			if (!fileData.empty())
				std::cerr << "Texture file is too large: " << texturePath << '\n';
			return false;
		}

		ComInitialization com;
		if (!com.IsUsable())
		{
			std::cerr << "Failed to initialize COM for texture decoding: " << texturePath << '\n';
			return false;
		}

		using Microsoft::WRL::ComPtr;
		ComPtr<IWICImagingFactory> factory;
		ComPtr<IWICStream> stream;
		ComPtr<IWICBitmapDecoder> decoder;
		ComPtr<IWICBitmapFrameDecode> frame;
		ComPtr<IWICFormatConverter> converter;
		std::vector<std::uint8_t> pixelData;
		UINT width = 0;
		UINT height = 0;
		HRESULT result = CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
			IID_PPV_ARGS(factory.GetAddressOf()));
		do
		{
			if (FAILED(result))
				break;

			result = factory->CreateStream(stream.GetAddressOf());
			if (FAILED(result))
				break;

			result = stream->InitializeFromMemory(fileData.data(), static_cast<DWORD>(fileData.size()));
			if (FAILED(result))
				break;

			result = factory->CreateDecoderFromStream(stream.Get(), nullptr, WICDecodeMetadataCacheOnLoad, decoder.GetAddressOf());
			if (FAILED(result))
				break;

			result = decoder->GetFrame(0, frame.GetAddressOf());
			if (FAILED(result))
				break;

			result = frame->GetSize(&width, &height);
			if (FAILED(result) || width == 0 || height == 0)
			{
				result = E_FAIL;
				break;
			}

			const std::uint64_t stride = static_cast<std::uint64_t>(width) * 4;
			const std::uint64_t bufferSize = stride * height;
			if (stride > (std::numeric_limits<UINT>::max)() || bufferSize > (std::numeric_limits<UINT>::max)())
			{
				result = E_FAIL;
				break;
			}

			result = factory->CreateFormatConverter(converter.GetAddressOf());
			if (FAILED(result))
				break;

			result = converter->Initialize(frame.Get(), GUID_WICPixelFormat32bppRGBA, WICBitmapDitherTypeNone,
				nullptr, 0.0, WICBitmapPaletteTypeCustom);
			if (FAILED(result))
				break;

			pixelData.resize(static_cast<std::size_t>(bufferSize));
			result = converter->CopyPixels(nullptr, static_cast<UINT>(stride), static_cast<UINT>(bufferSize), pixelData.data());
		} while (false);

		if (FAILED(result))
		{
			std::cerr << "Failed to decode texture image: " << texturePath << '\n';
			return false;
		}

		Graphics::ReleaseTexture(this);
		_width = width;
		_height = height;
		_pixelData = pixelData;
		_texturePath = texturePath;
		return true;
	}

	bool Texture2D::IsLoaded() const
	{
		return !_pixelData.empty();
	}

	std::uint32_t Texture2D::GetWidth() const
	{
		return _width;
	}

	std::uint32_t Texture2D::GetHeight() const
	{
		return _height;
	}

	TexturePixelFormat Texture2D::GetPixelFormat() const
	{
		return TexturePixelFormat::RGBA8;
	}

	const std::vector<std::uint8_t>& Texture2D::GetPixelData() const
	{
		return _pixelData;
	}

	void Texture2D::OnDestroy()
	{
		Graphics::ReleaseTexture(this);
	}
}
