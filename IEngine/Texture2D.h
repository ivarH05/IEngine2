#pragma once
#include "Object.h"
#include <cstdint>
#include <string>
#include <vector>

namespace IEngine
{
    enum class TexturePixelFormat : std::uint8_t
    {
        RGBA8
    };

    class Texture2D :
        public Object
    {
	private:
        std::string _texturePath;
        std::uint32_t _width = 0;
        std::uint32_t _height = 0;
        std::vector<std::uint8_t> _pixelData;

	public:
		Texture2D(std::string texturePath = "Engine/Rendering/Textures/Checker.png");
		Texture2D(std::uint32_t width, std::uint32_t height, const std::vector<std::uint8_t>& pixels);

		bool Load(std::string texturePath);
		bool IsLoaded() const;
		std::uint32_t GetWidth() const;
        std::uint32_t GetHeight() const;
        TexturePixelFormat GetPixelFormat() const;
        const std::vector<std::uint8_t>& GetPixelData() const;
        virtual void OnDestroy() override;
    };
}
