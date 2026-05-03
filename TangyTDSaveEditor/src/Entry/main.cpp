#include "sppch.h"

#include "ApplicationCore/Application.h"

int main( int count, char** ppArgs ) 
{
	Application::Get().Run();

	return 0;
}

#if defined(SAT_DIST) && defined(SAT_PLATFORM_WINDOWS)
#include <Windows.h>

int WinMain( HINSTANCE instance, HINSTANCE prevInstance, LPSTR lpCmdLine, int nShowCmd ) 
{
	Application::Get().Run();

	return EXIT_SUCCESS;
}

#endif
