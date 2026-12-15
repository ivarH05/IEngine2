#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace IEngine
{
	class FileManager
	{
	public:
		static std::string ReadTextFile(const std::string& path);
		static std::vector<std::uint8_t> ReadBinaryFile(const std::string& path);
	};
}