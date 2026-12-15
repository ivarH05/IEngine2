#include "FileManager.h"
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>

namespace IEngine
{
	std::string FileManager::ReadTextFile(const std::string& path)
	{
		std::ifstream file(path);
		if (!file)
		{
			std::cerr << "Failed to open shader file: " << path << '\n';
			return {};
		}

		std::stringstream buffer;
		buffer << file.rdbuf();
		return buffer.str();
	}

	// Full Disclosure, This method was written by Chat GPT
	std::vector<std::uint8_t> FileManager::ReadBinaryFile(const std::string& path)
	{
		std::ifstream file(path, std::ios::binary | std::ios::ate);
		if (!file)
		{
			std::cerr << "Failed to open file: " << path << '\n';
			return {};
		}

		const std::streamoff fileSize = file.tellg();
		if (fileSize <= 0 || static_cast<std::uintmax_t>(fileSize) > std::numeric_limits<std::size_t>::max()
			|| fileSize > std::numeric_limits<std::streamsize>::max())
		{
			std::cerr << "Invalid file size: " << path << '\n';
			return {};
		}

		std::vector<std::uint8_t> data(static_cast<std::size_t>(fileSize));
		file.seekg(0, std::ios::beg);
		file.read(reinterpret_cast<char*>(data.data()), static_cast<std::streamsize>(data.size()));
		if (!file)
		{
			std::cerr << "Failed to read file: " << path << '\n';
			return {};
		}

		return data;
	}
}
