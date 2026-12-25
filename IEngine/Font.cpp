#include "Font.h"
#include <Windows.h>
#include <iostream>
#include <vector>

#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "user32.lib")



// Full disclosure, this class was heavily influenced by both Gemini and ChatGPT, 
// Its definetly not all AI written, but i did not know about like any of the windows 
// API stuff for rendering text, so I asked ChatGPT to help me out with that.

// My own idea originally was to create an atlas of all characters and split each character
// into its own mesh, which i think is what Unity's TMPro does, but idk, and i couldnt be 
// bothered after learning windows has a simpler way
namespace IEngine
{
	namespace
	{
		std::wstring ToWideText(const std::string& text)
		{
			int textLength = static_cast<int>(text.size());
			int wideTextLength = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text.data(), textLength, nullptr, 0);
			if (wideTextLength == 0)
				return L"";

			std::wstring wideText(static_cast<std::size_t>(wideTextLength), L'\0');
			if (MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text.data(), textLength, wideText.data(), wideTextLength) == 0)
				return L"";
			return wideText;
		}

		struct TextCanvas
		{
			HDC dc = nullptr;
			HBITMAP bitmap = nullptr;
			HFONT font = nullptr;
			HGDIOBJ oldBitmap = nullptr;
			HGDIOBJ oldFont = nullptr;
			void* bitmapPixels = nullptr;

			// Release the Windows resources even if rendering fails.
			~TextCanvas()
			{
				if (oldFont != nullptr && oldFont != HGDI_ERROR)
					SelectObject(dc, oldFont);
				if (oldBitmap != nullptr && oldBitmap != HGDI_ERROR)
					SelectObject(dc, oldBitmap);
				if (font != nullptr)
					DeleteObject(font);
				if (bitmap != nullptr)
					DeleteObject(bitmap);
				if (dc != nullptr)
					DeleteDC(dc);
			}

			bool Create(int fontSize, int width, int height)
			{
				BITMAPINFO bitmapInfo{};
				bitmapInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
				bitmapInfo.bmiHeader.biWidth = width;
				bitmapInfo.bmiHeader.biHeight = -height;
				bitmapInfo.bmiHeader.biPlanes = 1;
				bitmapInfo.bmiHeader.biBitCount = 32;
				bitmapInfo.bmiHeader.biCompression = BI_RGB;

				dc = CreateCompatibleDC(nullptr);
				if (dc != nullptr)
					bitmap = CreateDIBSection(dc, &bitmapInfo, DIB_RGB_COLORS, &bitmapPixels, nullptr, 0);

				font = CreateFontW(-fontSize, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
					DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY,
					DEFAULT_PITCH | FF_DONTCARE, L"");

				if (dc == nullptr || bitmap == nullptr || bitmapPixels == nullptr || font == nullptr)
					return false;

				oldBitmap = SelectObject(dc, bitmap);
				oldFont = SelectObject(dc, font);
				return oldBitmap != nullptr && oldBitmap != HGDI_ERROR && oldFont != nullptr && oldFont != HGDI_ERROR;
			}

			bool Draw(const std::wstring& text, int width, int height)
			{
				PatBlt(dc, 0, 0, width, height, BLACKNESS);
				SetBkMode(dc, TRANSPARENT);
				SetTextColor(dc, RGB(255, 255, 255));
				RECT bounds{ 0, 0, width, height };
				return DrawTextW(dc, text.data(), static_cast<int>(text.size()), &bounds, DT_LEFT | DT_TOP | DT_WORDBREAK | DT_NOPREFIX) != 0;
			}

			std::vector<std::uint8_t> GetPixels(int width, int height)
			{
				std::vector<std::uint8_t> pixels(width * height * 4);
				GdiFlush();
				const std::uint8_t* sourcePixels = static_cast<const std::uint8_t*>(bitmapPixels);
				for (int y = 0; y < height; y++)
				{
					for (int x = 0; x < width; x++)
					{
						std::size_t sourceIndex = (static_cast<std::size_t>(height - 1 - y) * width + x) * 4;
						std::size_t pixelIndex = (static_cast<std::size_t>(y) * width + x) * 4;
						pixels[pixelIndex] = 255;
						pixels[pixelIndex + 1] = 255;
						pixels[pixelIndex + 2] = 255;
						pixels[pixelIndex + 3] = sourcePixels[sourceIndex];
					}
				}
				return pixels;
			}
		};
	}

	Pointer<Texture2D> Font::RenderText(const std::string& text, int fontSize, int width, int height) const
	{
		if (text == "")
			return nullptr;

		std::wstring wideText = ToWideText(text);
		if (wideText.empty())
			return nullptr;

		TextCanvas canvas;
		if (!canvas.Create(fontSize, width, height))
			return nullptr;

		if (!canvas.Draw(wideText, width, height))
			return nullptr;

		std::vector<std::uint8_t> pixels = canvas.GetPixels(width, height);
		return new Texture2D(static_cast<std::uint32_t>(width), static_cast<std::uint32_t>(height), pixels);
	}
}
