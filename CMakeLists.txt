cmake_minimum_required(VERSION 3.24)

project(SolarEngineNeo)

include(FetchContent)

############################################## GET EXTERNAL LIBRARIES

################### SDL3 (DLL)
# Tell Cmake not no build the examples
set(SDL_SHARED ON CACHE BOOL "Build shared SDL3" FORCE)
set(SDL_STATIC OFF CACHE BOOL "Do not build static SDL3" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "Do not build SDL3 test support" FORCE)
set(SDL_TEST OFF CACHE BOOL "Do not build SDL3 tests" FORCE)
set(SDL_EXAMPLES OFF CACHE BOOL "Do not build SDL3 examples" FORCE)

# Download the repository from GitHub
FetchContent_Declare( # SDL
	SDL3
	GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
	GIT_TAG release-3.4.16
	GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(SDL3)

# SDL IMAGE
set(SDLIMAGE_AVIF OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_JPG OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_WEBP OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_TIF OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_JXL OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_PNG ON CACHE BOOL "" FORCE)
set(SDLIMAGE_BACKEND_STB ON CACHE BOOL "" FORCE)
set(SDLIMAGE_VENDORED OFF CACHE BOOL "" FORCE)
FetchContent_Declare( 
	SDL3_image
	GIT_REPOSITORY https://github.com/libsdl-org/SDL_image.git
	GIT_TAG release-3.4.8
	GIT_SHALLOW TRUE
	GIT_SUBMODULES ""
)
FetchContent_MakeAvailable(SDL3_image)

# ImGui
FetchContent_Declare(
	ImGui
	GIT_REPOSITORY https://github.com/ocornut/imgui.git
	GIT_TAG v1.93.1
	GIT_SHALLOW TRUE
	
)
FetchContent_MakeAvailable(ImGui)

add_library(ImGui STATIC
	imgui.cpp
	imgui_demo.cpp
	imgui_draw.cpp
	imgui_tables.cpp
	imgui_widgets.cpp
	backends/imgui_impl_sdl3.cpp
	backends/imgui_impl_sdlrenderer3.cpp
)

target_include_directories( ImGui PUBLIC 
	${ImGui_SOURCE_DIR}
	${ImGui_SOURCE_DIR}/backends
)

target_link_libraries(ImGui PUBLIC SDL3::SDL3)
########################################### ADD ENGINE LIBRARY AND GAME .EXE
# Define the engine as a library
add_library(Engine STATIC 
	Engine/src/Engine.cpp
	Engine/src/Renderer.cpp
	Engine/src/ObjectComponentSystem.cpp
	Engine/src/Component.cpp
	Engine/src/GameObject.cpp
)
target_include_directories(Engine PUBLIC Engine/include)
target_compile_features(Engine PUBLIC cxx_std_20)
target_link_libraries(Engine PRIVATE SDL3::SDL3 SDL3_image::SDL3_image ImGui)

# Define DemoGame as a library
add_library(DemoGame STATIC DemoGame/src/DemoGame.cpp)
target_include_directories(DemoGame PUBLIC DemoGame/include imgui)
target_link_libraries(DemoGame PUBLIC Engine)

# Define CoreGame as an executable
add_executable(CoreGame CoreGame/src/CoreGame.cpp)
target_link_libraries(CoreGame PUBLIC Engine)
target_link_libraries(CoreGame PRIVATE DemoGame)

foreach(app IN ITEMS DemoGame)
	add_custom_command(TARGET CoreGame POST_BUILD
	COMMAND ${CMAKE_COMMAND} -E copy_directory
	${CMAKE_SOURCE_DIR}/Resources
	$<TARGET_FILE_DIR:CoreGame>/Resources
)
    if(WIN32)
        add_custom_command(TARGET ${app} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                $<TARGET_FILE:SDL3::SDL3> $<TARGET_FILE_DIR:${app}>
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                $<TARGET_FILE:SDL3_image::SDL3_image> $<TARGET_FILE_DIR:${app}>
            VERBATIM
        )
    endif()
endforeach()