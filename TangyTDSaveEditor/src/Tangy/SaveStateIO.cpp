#include "sppch.h"
#include "SaveStateIO.h"

std::shared_ptr<SaveState> SaveStateIO::Read( const std::filesystem::path& rPath )
{
	std::shared_ptr<SaveState> state = std::make_shared<SaveState>();

	std::ifstream stream( rPath, std::ios::in | std::ios::binary );
	
	stream.seekg( 0, std::ios_base::end );
	auto size = static_cast< size_t >( stream.tellg() );
	stream.seekg( 0, std::ios_base::beg );

	stream.read( reinterpret_cast< char* >( state.get() ), size );

	stream.close();

	return state;
}

void SaveStateIO::Write( const std::filesystem::path& rPath, const std::shared_ptr<SaveState> saveState )
{
	auto savePath = rPath;
	savePath /= "save.cake";

	std::ofstream fout( savePath, std::ios::binary | std::ios::trunc );

	fout.write( reinterpret_cast< char* >( saveState.get() ), sizeof( SaveState ) );

	fout.close();
}
