#include "sppch.h"
#include "Application.h"

#include <ShObjIdl.h>
#include <ShlObj.h>

#include <thread>

Application::Application()
{
	m_Window.Create( 1280u, 720u );
}

Application::~Application()
{

}

void Application::Run()
{
	m_RendererContext.Create();

	m_UILayer.Init();

	while( m_Running )
	{
		m_Window.PollEvents();

		if( !m_Window.Minimized() )
		{
			// New frame vvvv
			m_RendererContext.Begin();
			{
				BuildRenderCommands();
			}
			m_RendererContext.End();
		}
		else
			std::this_thread::sleep_for( std::chrono::milliseconds( 1 ) );

		const float time = ( float ) m_Window.GetTime();
		const float frametime = time - m_LastFrameTime;

		m_Timestep = std::min<float>( frametime, 0.0333f );
		m_LastFrameTime = time;
	}

	m_UILayer.Terminate();
	m_RendererContext.Terminate();
}

void Application::BuildRenderCommands()
{
	m_UILayer.OnUpdate( m_Timestep );
	m_EditorLayer.OnUpdate( m_Timestep );

	// ImGui
	m_UILayer.BeginRender();

	m_EditorLayer.OnImGuiRender();

	m_UILayer.EndRender();
}

void Application::Close()
{
	m_Running = false;
}

void Application::OnResize( uint32_t w, uint32_t h )
{
	m_RendererContext.Resize( w, h );
}

std::filesystem::path Application::OpenFolder() const
{
	std::filesystem::path path;

	::IFileOpenDialog* pFileOpen = nullptr;
	::PWSTR pszFilePath = 0;

	if( FAILED( ::CoInitialize( nullptr ) ) )
	{
		return path;
	}

	// Create the object.
	::HRESULT hr = ::CoCreateInstance( CLSID_FileOpenDialog, NULL, CLSCTX_ALL, IID_IFileOpenDialog, ( void** ) &pFileOpen );

	if( FAILED( hr ) )
	{
		return path;
	}

	::DWORD dwOptions;
	pFileOpen->GetOptions( &dwOptions );
	pFileOpen->SetOptions( dwOptions | FOS_PICKFOLDERS );

	// Show the dialog.
	hr = pFileOpen->Show( ( HWND ) m_Window.GetNativeWindow() );

	// Get the file name from the dialog.
	if( FAILED( hr ) )
	{
		return path;
	}

	::IShellItem* pItem;
	hr = pFileOpen->GetResult( &pItem );

	if( SUCCEEDED( hr ) )
	{
		hr = pItem->GetDisplayName( SIGDN_DESKTOPABSOLUTEPARSING, &pszFilePath );

		path = std::filesystem::path( pszFilePath );

		::CoTaskMemFree( pszFilePath );
	}

	if( pItem )
		pItem->Release();

	pFileOpen->Release();
	pFileOpen = NULL;

	::CoUninitialize();

	return path;
}
