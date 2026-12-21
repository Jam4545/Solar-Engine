cmake_minimum_required(VERSION 3.24)

project(SolarEngine)

include(FetchContent)



# Define DemoGame as a library
add_library(DemoGame STATIC # INCLUDE ALL CPP FILES USED IN YOUR GAME BELOW
	DemoGame/src/DemoApp.cpp
	DemoGame/src/DemoScene.cpp
	DemoGame/src/DemoScene2.cpp
	DemoGame/src/TitleScreenScene.cpp

	DemoGame/src/Systems/PlayerInputSystem.cpp
	DemoGame/src/Systems/FlickerSystem.cpp
	DemoGame/src/Systems/BallSpawnerSystem.cpp
	DemoGame/src/Systems/LevelFinishSystem.cpp
	DemoGame/src/Systems/DeletionPlaneSystem.cpp
)

# Unless you know what you're doing, it is not reccomended that you edit anything below this line!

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
set(SDLIMAGE_AVIF ON CACHE BOOL "" FORCE)
set(SDLIMAGE_JPG ON CACHE BOOL "" FORCE)
set(SDLIMAGE_WEBP ON CACHE BOOL "" FORCE)
set(SDLIMAGE_TIF ON CACHE BOOL "" FORCE)
set(SDLIMAGE_JXL ON CACHE BOOL "" FORCE)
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
	imgui
	GIT_REPOSITORY https://github.com/ocornut/imgui.git
	GIT_TAG v1.93.1-docking
	GIT_SHALLOW TRUE
	
)
FetchContent_MakeAvailable(imgui)

add_library(imgui STATIC
	${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
	${imgui_SOURCE_DIR}/imgui_demo.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_sdl3.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_sdlrenderer3.cpp
)
target_include_directories(imgui PUBLIC ${imgui_SOURCE_DIR})
target_link_libraries(imgui PUBLIC SDL3::SDL3)

#EnTT
FetchContent_Declare(
	EnTT
	GIT_REPOSITORY https://github.com/skypjack/entt.git
	GIT_TAG v3.16.0
)

set(ENTT_INSTALL TRUE)
set(ENTT_INCLUDE_HEADERS TRUE)

FetchContent_MakeAvailable(EnTT)

set(LIBRARY_OUTPUT_PATH "${CMAKE_BINARY_DIR}")
set(EXECUTABLE_OUTPUT_PATH "${CMAKE_BINARY_DIR}")

# Box2d
FetchContent_Declare(
	box2d
	GIT_REPOSITORY https://github.com/erincatto/box2d.git
	GIT_TAG v3.2.0
	GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(box2d)

########################################### ADD ENGINE LIBRARY AND GAME .EXE
# Define the engine as a library
add_library(Engine STATIC 
	Engine/src/Engine.cpp
	Engine/src/BaseApplication.cpp

	Engine/src/Renderer.cpp
	Engine/src/ObjectComponentSystem.cpp
	Engine/src/InputManager.cpp
	Engine/src/TimeManager.cpp
	Engine/src/ResourceManager.cpp

	Engine/src/Scene.cpp

	Engine/src/Systems/System.cpp
	Engine/src/Systems/RenderSystem.cpp
	Engine/src/Systems/ParentChildSystem.cpp
	Engine/src/Systems/CollisionSystem.cpp
	Engine/src/Systems/PhysicsSystem.cpp
)

target_include_directories(Engine PUBLIC Engine/include
${SDL3_SOURCE_DIR}/include
${SDL3_image_SOURCE_DIR}/include

${imgui_SOURCE_DIR}
${imgui_SOURCE_DIR}/backends

${EnTT_SOURCE_DIR}/single_include
)
target_compile_features(Engine PUBLIC cxx_std_20)
target_link_libraries(Engine PUBLIC SDL3::SDL3 SDL3_image::SDL3_image imgui EnTT::EnTT box2d)

target_include_directories(DemoGame PUBLIC DemoGame/include)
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
				COMMAND ${CMAKE_COMMAND} -E copy_if_different
                $<TARGET_FILE:imgui> $<TARGET_FILE_DIR:${app}>
            VERBATIM
        )
    endif()
endforeach()