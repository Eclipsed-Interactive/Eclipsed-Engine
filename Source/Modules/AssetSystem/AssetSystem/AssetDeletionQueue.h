#pragma once

#include <unordered_map>
#include "Core/GUID.h"

#include "AssetSystem.Core.hpp"

namespace Eclipse::AssetSystem
{
	class ASSETSYSTEM_API AssetDeletionQueue
	{
	public:
		static void MarkForDelete(GUID guid);
		static void ProcessPendingForDelete();

	private:
		static inline std::vector<GUID> pendingForDelete;
	};
}