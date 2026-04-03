#include "sppch.h"

#if OLD
#include "Tangy/TangyTD.h"

#include <iostream>
#include <filesystem>
#include <fstream>

SaveState* pSaveState = nullptr;

/*
* 
* 
* void __cdecl give_skillpoints(char *param_1)

{
  int iVar1;

  iVar1 = atoi(param_1);
  (gameState->saveState).level = iVar1 + (gameState->saveState).level;
  return;
}
*/
static void AwardSkillPoint( uint32_t n )
{
	pSaveState->Level += n;
}

static void AwardStars( uint32_t n )
{
	pSaveState->EarnedStars += n;
}


int zinmain( int count, char** ppArgs )
{
	{
		const std::filesystem::path savePath( "E:\\SteamLibrary\\steamapps\\common\\Tangy TD\\saves\\save - Copy.cake" );
	
		std::ifstream stream( savePath, std::ios::binary | std::ios::in );

		stream.seekg( 0, std::ios_base::end );
		auto size = static_cast< size_t >( stream.tellg() );
		stream.seekg( 0, std::ios_base::beg );

		pSaveState = new SaveState();
		stream.read( reinterpret_cast< char* >( pSaveState ), size );

		stream.close();
	}

		auto xpSaveState = new SaveState();
	{
		const std::filesystem::path savePath( "E:\\SteamLibrary\\steamapps\\common\\Tangy TD\\saves\\save.cake" );

		std::ifstream stream( savePath, std::ios::binary | std::ios::in );

		stream.seekg( 0, std::ios_base::end );
		auto size = static_cast< size_t >( stream.tellg() );
		stream.seekg( 0, std::ios_base::beg );

		stream.read( reinterpret_cast< char* >( xpSaveState ), size );

		stream.close();
	}

	AwardSkillPoint( 443 );

	{
		const std::filesystem::path savePath( "E:\\SteamLibrary\\steamapps\\common\\Tangy TD\\saves\\save.cake" );

		std::ofstream fout( savePath, std::ios::binary | std::ios::in );
		fout.write( reinterpret_cast< char* >( pSaveState ), sizeof( SaveState ) );
	}
}
#endif