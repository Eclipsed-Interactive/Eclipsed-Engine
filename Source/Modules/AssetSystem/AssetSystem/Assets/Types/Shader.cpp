#include "Shader.h"

#include <AssetSystem/Assets/Data/ShaderData.hpp>

namespace Eclipse
{
	ASSET_ASSIGNMENT_OPERATORS_IMPL(Shader);

	Shader::Shader(AssetSystem::AssetData* aData, GUID aGuid)
		: myGuid(aGuid), myData(reinterpret_cast<AssetSystem::ShaderData*>(aData))
	{
		myData->IncreaseRefCount();
	}
	
	unsigned int Shader::ShaderID() const
	{
		return myData->shaderID;
	}
	
	AssetSystem::ShaderType Shader::Type() const
	{
		return myData->type;
	}
	
	bool Shader::IsReady() const
	{
		return myData != nullptr;
	}
}
