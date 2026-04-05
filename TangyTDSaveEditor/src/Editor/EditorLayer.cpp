#include "sppch.h"
#include "EditorLayer.h"

#include "ApplicationCore/Application.h"

#include "Tangy/SaveStateIO.h"

#include "ImGui/ImGuiAuxiliary.h"

#include <imgui.h>
#include <imgui_internal.h>

EditorLayer::EditorLayer()
{
	// Try find suitable path for saves dir.
	// Start with most common C drive path
	m_SaveFileDirectory = "C:\\Program Files (x86)\\Steam\\steamapps\\common\\Tangy TD\\saves";

	m_ShowSetSaveDirFolder = !std::filesystem::exists( m_SaveFileDirectory );
}

EditorLayer::~EditorLayer()
{

}

void EditorLayer::OnUpdate( float ts )
{

}

void EditorLayer::OnImGuiRender()
{
	// Draw dockspace.
	ImGui::DockSpaceOverViewport( 0, ImGui::GetWindowViewport() );

	if( ImGui::BeginMainMenuBar() )
	{
		if( ImGui::BeginMenu( "File" ) )
		{
			if( ImGui::MenuItem( "Change Directory" ) )
			{
				m_SaveState.reset();
				m_SaveFilePaths.clear();
				m_ShowSetSaveDirFolder = true;
			}

			if( ImGui::MenuItem( "Save" ) )
			{
				SaveStateIO::Write( m_SaveFileDirectory, m_SaveState );
			}

			if( ImGui::MenuItem( "Close" ) )
			{
				m_SaveState.reset();
				m_ShowPickSaveFilePopup = true;
			}

			if( ImGui::MenuItem( "Quit" ) )
			{
				Application::Get().Close();
			}

			ImGui::EndMenu();
		}

		ImGui::EndMainMenuBar();
	}

	if( m_ShowSetSaveDirFolder ) DrawSetSaveDirPopup();
	if( m_ShowPickSaveFilePopup ) DrawPickSavePopup();
	
	if( m_SaveState )
		DrawSaveEditor();
}

void EditorLayer::DrawSetSaveDirPopup()
{
	ImGui::OpenPopup( "Could not find saves directory!##nodir" );

	if( ImGui::BeginPopupModal( "Could not find saves directory!##nodir", nullptr, ImGuiWindowFlags_NoSavedSettings ) )
	{
		ImGui::Text( "Could not find the directory \"%s\"", m_SaveFileDirectory.string().c_str() );
		ImGui::Text( "Please select another one." );
		ImGui::Text( "Path could be like \\\\mypath\\foo\\bar\\saves" );

		Auxiliary::InputText( "##folderpath", &m_SelectedSaveFileDirectory, ImGuiInputTextFlags_ReadOnly );
		ImGui::SameLine();
		if( ImGui::Button( "Browse" ) ) 
		{
			const auto path = Application::Get().OpenFolder();
			if( !path.empty() )
			{
				m_SelectedSaveFileDirectory = path.string();
			}
		}

		ImGui::Separator();

		{
			Auxiliary::ScopedDisabledFlag disabledIf( m_SelectedSaveFileDirectory.empty() );

			if( ImGui::Button( "Ok" ) )
			{
				m_SaveFileDirectory = m_SelectedSaveFileDirectory;
				m_ShowSetSaveDirFolder = false;

				m_ShowPickSaveFilePopup = true;

				GatherSaveFiles();

				ImGui::CloseCurrentPopup();
			}
		}

		ImGui::EndPopup();
	}
}

void EditorLayer::GatherSaveFiles()
{
	for( const auto& rEntry : std::filesystem::directory_iterator( m_SaveFileDirectory ) )
	{
		auto& rPath = rEntry.path();
		if( rPath.extension() != ".cake" )
			continue;

		m_SaveFilePaths.push_back( rPath );
	}
}

void EditorLayer::DrawPickSavePopup()
{
	ImGui::OpenPopup( "Pick save file##picksavf" );

	if( ImGui::BeginPopupModal( "Pick save file##picksavf", nullptr, ImGuiWindowFlags_NoSavedSettings ) )
	{
		ImGui::Text( "Please select a save file from the list below." );

		if( ImGui::BeginListBox( "##saves", ImVec2( -FLT_MIN, 0.0f ) ) )
		{
			size_t index = 0llu;
			for( const auto& rPath : m_SaveFilePaths )
			{
				const std::string& rName = rPath.stem().string();
				bool selected = ( index == m_SelectedSaveFileIndex );

				if( ImGui::Selectable( rName.c_str(), selected ) )
				{
					m_SelectedSaveFileIndex = index;
				}

				++index;
			}

			ImGui::EndListBox();
		}

		ImGui::Separator();

		Auxiliary::DisabledFlag disabledIf( m_SelectedSaveFileIndex == -1 );

		if( ImGui::Button( "Done" ) )
		{
			m_SaveState = SaveStateIO::Read( m_SaveFilePaths[ m_SelectedSaveFileIndex ] );

			m_ShowPickSaveFilePopup = false;
			ImGui::CloseCurrentPopup();
		}

		disabledIf.Pop();

		ImGui::SameLine();

		if( ImGui::Button( "Quit" ) )
		{
			Application::Get().Close();
		}

		ImGui::EndPopup();
	}
}

void EditorLayer::DrawSaveEditor()
{
	ImGui::Begin( "Editor" );

	ImGui::SeparatorText( "Basic Information" );
	ImGui::Text( "Save format version: %i", m_SaveState->Version );

	ImGui::SeparatorText( "Editable" );

	ImGui::Text( "Skillpoints" );
	ImGui::SameLine();
	if( ImGui::InputScalarN( "##level", ImGuiDataType_U32, &m_SaveState->Level, 1 ) )
	{
		m_SaveState->Level = std::clamp( m_SaveState->Level, 0u, 999u );
	}

	ImGui::Text( "Stars Earned" );
	ImGui::SameLine();
	ImGui::InputScalarN( "##EarnedStars", ImGuiDataType_U32, &m_SaveState->EarnedStars, 1 );

	ImGui::End();
}
