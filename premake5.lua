workspace "TangyTD"
	architecture "x64"
	startproject "TangyTDSaveEditor"
	warnings "Default"

	configurations { "Debug", "Dist" }

	flags { "MultiProcessorCompile" }
	debugformat "c7"

	filter "action:vs*"
		linkoptions { "/ignore:4006" }

outputdir = "%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}"

-- Include directories relative to root folder (solution directory)
IncludeDir = {}
IncludeDir["glfw"] = "%{wks.location}/TangyTDSaveEditor/vendor/glfw/include"
IncludeDir["ImGui"] = "%{wks.location}/TangyTDSaveEditor/vendor/imgui"
IncludeDir["glm"] = "%{wks.location}/TangyTDSaveEditor/vendor/glm"

-- // -Dependencies-- 
group "Dependencies"
	include "TangyTDSaveEditor/vendor/imgui"
-- // -Dependencies-- 

-- // -Editor-- 
group "Application"
	include "TangyTDSaveEditor/TangyTDSaveEditor"
-- // -Editor-- 
