#pragma once

#include "Tangy/TangyTD.h"

#include <filesystem>

class EditorLayer
{
public:
	EditorLayer();
	~EditorLayer();

	void OnUpdate( float ts );
	void OnImGuiRender();

private:
	void DrawSetSaveDirPopup();
	void GatherSaveFiles();
	void DrawPickSavePopup();
	void DrawSaveEditor();

private:
	std::filesystem::path m_SaveFileDirectory;
	std::string m_SelectedSaveFileDirectory;
	std::vector<std::filesystem::path> m_SaveFilePaths;

	std::shared_ptr<SaveState> m_SaveState;
	int64_t m_SelectedSaveFileIndex = -1;

	bool m_ShowSetSaveDirFolder = false;
	bool m_ShowPickSaveFilePopup = false;
};
