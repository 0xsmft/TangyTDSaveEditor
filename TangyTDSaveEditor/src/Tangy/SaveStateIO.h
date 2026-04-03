#pragma once

#include "TangyTD.h"
#include <memory>

class SaveStateIO
{
public:
	static std::shared_ptr<SaveState> Read( const std::filesystem::path& rPath );
	static void Write( const std::filesystem::path& rPath, const std::shared_ptr<SaveState> saveState );

};
