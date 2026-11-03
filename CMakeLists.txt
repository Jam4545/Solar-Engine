cmake_minimum_required(VERSION 3.24)

project(SolarEngineNeo)

include(FetchContent)

############################################## GET EXTERNAL LIBRARIES

################### SDL3 (DLL)
# Tell Cmake not no build the examples
set(SDL_SHARED ON CACHE BOOL "Build shared SDL3" FORCE);
set(SDL_STATIC OFF CACHE BOOL "Do not build static SDL3" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "Do not build SDL3 test support" FORCE)
set(SDL_TEST OFF CACHE BOOL "Do not build SDL3 tests" FORCE)
set(SDL_EXAMPLES OFF CACHE BOOL "Do not build SDL3 examples" FORCE)

# Download the repository from GitHub
FetchContent_Declare(
	SDL3
	GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
	GIT_TAG release-3.4.16
	GIT_SHALLOW TRUE
)

# Make SDL3 available
FetchContent_MakeAvailable(SDL3)

############################################# ADD ENGINE LIBRARY AND GAME .EXE
# Define the engine as a library
add_library(Engine STATIC 
Engine/src/Engine.cpp
)
target_include_directories(Engine PUBLIC Engine/include)
target_compile_features(Engine PUBLIC cxx_std_20)

add_library(DemoGame STATIC DemoGame/src/DemoGame.cpp)

add_executable(CoreGame CoreGame/CoreGame.cpp)
target_link_libraries(Engine PRIVATE SDL3::SDL3)
target_link_libraries(DemoGame PUBLIC Engine)
target_link_libraries(CoreGame PRIVATE DemoGame)

if(WIN32)
	add_custom_target(StageRuntime
		COMMAND ${CMAKE_COMMAND} -E copy_if_different
			$<TARGET_FILE:SDL3::SDL3> $<TARGET_FILE_DIR:CoreGame>
		VERBATIM)
	add_dependencies(CoreGame StageRuntime)
endif()