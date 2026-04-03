project "TangyTDSaveEditor"
	kind "ConsoleApp"
	language "C++"
	cppdialect "C++23"
	warnings "Default"

	targetdir ("../bin/" .. outputdir .. "/%{prj.name}")
	objdir ("../bin-int/" .. outputdir .. "/%{prj.name}")

	pchheader "sppch.h"
	pchsource "src/sppch.cpp"

	files
	{
		"src/**.h",
		"src/**.cpp",
		"vendor/glm/glm/**.hpp",
		"vendor/glm/glm/**.inl",
	}

	defines
	{
		"GLM_ENABLE_EXPERIMENTAL",
	}

	includedirs
	{
		"src",
		"%{IncludeDir.ImGui}",
		"%{IncludeDir.glm}",
		"%{IncludeDir.glfw}",
	}

	links 
	{
		"ImGui"
	}

	filter "system:not windows"
		systemversion "latest"
		
	filter "system:linux"
		systemversion "latest"

		links 
		{
			"pthread",
			"dl",
			"m",
			"X11",
			"Xrandr",
			"vulkan",
			"vulkan-1"
		}

		defines
		{
			"SAT_PLATFORM_LINUX"
		}


	filter "system:windows"
		systemversion "latest"

        defines
        {
            "GLFW_EXPOSE_NATIVE_WIN32"
        }

        links 
        {
            "vendor/glfw/Bin/Windows-x64/glfw3_mt.lib",
            "d3d11"
        }

		defines
		{
			"SAT_PLATFORM_WINDOWS",
			"_CRT_SECURE_NO_WARNINGS"
		}

    filter "configurations:Debug"
        defines "SAT_DEBUG"
        runtime "Debug"
        symbols "on"

    filter "configurations:Dist"
        defines "SAT_DIST"
        runtime "Release"
        optimize "on"
        symbols "off"
     	kind "WindowedApp"
