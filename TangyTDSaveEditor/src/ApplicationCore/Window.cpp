#include "sppch.h"
#include "Window.h"

#include "Application.h"

Window::Window()
{
}

void Window::Create( uint32_t width, uint32_t height )
{
	glfwInit();

	// Disable default OpenGL API.
	glfwWindowHint( GLFW_CLIENT_API, GLFW_NO_API );
	m_pWindow = glfwCreateWindow( width, height, "TangyTD Save Editor v1.0.1", nullptr, nullptr );

	glfwSetWindowCloseCallback( m_pWindow,
		[]( GLFWwindow* pWindow )
	{
		Application::Get().Close();
	} );

	glfwSetFramebufferSizeCallback( m_pWindow, 
		[]( GLFWwindow* pWindow, int w, int h ) 
	{
		Application::Get().OnResize( w, h );
	} );
}

float Window::GetTime()
{
	return ( float ) glfwGetTime();
}

void Window::Destroy()
{
	glfwDestroyWindow( m_pWindow );
	glfwTerminate();
}

Window::~Window()
{
	Destroy();
}

void Window::PollEvents()
{
	glfwPollEvents();
}

bool Window::ShouldClose() const
{
	return glfwWindowShouldClose( m_pWindow );
}

void* Window::GetNativeWindow() const
{
	return ( void* ) glfwGetWin32Window( m_pWindow );
}

uint32_t Window::GetWidth() const
{
	int w, h;
	glfwGetWindowSize( m_pWindow, &w, &h );

	return ( uint32_t ) w;
}

uint32_t Window::GetHeight() const
{
	int w, h;
	glfwGetWindowSize( m_pWindow, &w, &h );

	return ( uint32_t ) h;
}

bool Window::Maximized() const
{
	return glfwGetWindowAttrib( m_pWindow, GLFW_MAXIMIZED );
}

bool Window::Minimized() const
{
	return glfwGetWindowAttrib( m_pWindow, GLFW_ICONIFIED );
}
