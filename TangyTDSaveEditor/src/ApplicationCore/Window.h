#pragma once

#include <GLFW/glfw3.h>
#include <GLFW/glfw3native.h>

class Window
{
public:
	Window();
	~Window();

	void Create( uint32_t width, uint32_t height );

	float GetTime();

	void PollEvents();
	bool ShouldClose() const;

public:
	GLFWwindow* GetGLFWWindow() const { return m_pWindow; }
	
	void* GetNativeWindow() const;

	uint32_t GetWidth() const;
	uint32_t GetHeight() const;

	bool Maximized() const;
	bool Minimized() const;

private:
	void Destroy();

private:
	GLFWwindow* m_pWindow = nullptr;
};
