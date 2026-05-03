#include "sppch.h"
#include "ImGuiLayer.h"

#include "ImGuiStyle.h"

#include "ApplicationCore/Application.h"

#include <imgui.h>
#include <backends/imgui_impl_dx11.h>
#include <backends/imgui_impl_glfw.h>

#include "EmbededFonts/NotoSansAll.embed"
#include "EmbededFonts/Atkinson.embed"

ImGuiLayer::ImGuiLayer()
{
}

ImGuiLayer::~ImGuiLayer()
{
}

void ImGuiLayer::Init()
{
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();

	ImGuiIO& rIO = ImGui::GetIO();
	rIO.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
	rIO.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls
	rIO.ConfigFlags |= ImGuiConfigFlags_DockingEnable;         // Enable Docking
	rIO.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;       // Enable Multi-Viewport / Platform Windows

	Styles::Dark();

	ImFontConfig cfg{};
	cfg.FontDataOwnedByAtlas = false;
	rIO.Fonts->AddFontFromMemoryTTF( ( void* ) GAtkinsonHyperlegibleNextRegularEmbedded, sizeof( GAtkinsonHyperlegibleNextRegularEmbedded ), 20.0f, &cfg );

	ImGui_ImplGlfw_InitForOther( Application::Get().GetWindow().GetGLFWWindow(), true );

	ImGui_ImplDX11_Init( Application::Get().GetRendererContext().GetDevice(), Application::Get().GetRendererContext().GetDeviceContext() );
}

void ImGuiLayer::Terminate()
{
	ImGui_ImplDX11_Shutdown();
	ImGui_ImplGlfw_Shutdown();

	ImGui::DestroyContext();
}

void ImGuiLayer::OnUpdate( float time )
{
}

void ImGuiLayer::OnImGuiRender()
{
}

void ImGuiLayer::BeginRender()
{
	ImGui_ImplDX11_NewFrame();
	ImGui_ImplGlfw_NewFrame();
	ImGui::NewFrame();
}

void ImGuiLayer::EndRender()
{
	ImGui::Render();
	ImGui_ImplDX11_RenderDrawData( ImGui::GetDrawData() );

	// Update and Render additional Platform Windows
	auto& rIO = ImGui::GetIO();
	if( rIO.ConfigFlags & ImGuiConfigFlags_ViewportsEnable )
	{
		ImGui::UpdatePlatformWindows();
		ImGui::RenderPlatformWindowsDefault();
	}
}
