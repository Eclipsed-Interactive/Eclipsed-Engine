#pragma once

#include <filesystem>

#include "Reflection.Core.hpp"

#include <Core/Standard//Traits/VectorTraits.hpp>

namespace Eclipse::Reflection
{
	class TypeDescriptor;
	class REFLECTION_API ReflectionGenerator final
	{
	public:
		static void Clear(const std::filesystem::path& path);
		static void Generate(const std::filesystem::path& path, const std::string& name, bool useStatic);
		static std::string GetModuleName(const std::filesystem::path& folder);

	private:
		static void GenerateFile(const std::filesystem::path& generationPath, const TypeDescriptor& descriptor);
		static void GenerateRegistratorFileDynamicInitiator(const std::filesystem::path& generationPath, const std::string& name);
		static void GenerateRegistratorFileStaticInitiator(const std::filesystem::path& generationPath, const std::string& name);
	};
}