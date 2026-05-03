#pragma once

#include "Window.h"
#include "Renderer/D3D11Context.h"
#include "ImGui/ImGuiLayer.h"
#include "Editor/EditorLayer.h"

class Application
{
public:
	[[nodiscard]] static inline Application& Get() { static Application _; return _; }
public:
	Application();
	~Application();

	void Run();
	void BuildRenderCommands();
	void Close();
	void OnResize( uint32_t w, uint32_t h );

	std::filesystem::path OpenFolder() const;

public:
	const Window& GetWindow() const { return m_Window; }
	const DirectXContext& GetRendererContext() const { return m_RendererContext; }

private:
	Window m_Window;
	DirectXContext m_RendererContext;
	ImGuiLayer m_UILayer;
	EditorLayer m_EditorLayer;

	bool m_Running = true;
	float m_Timestep = 0.0f, m_LastFrameTime = 0.0f;
};
