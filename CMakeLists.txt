cmake_minimum_required(VERSION 3.25)

project(game
	VERSION 0.1.0
	LANGUAGES C CXX)

# ---- Global settings ---------------------------------------------------------

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # compile_commands.json, read by clangd
set(CMAKE_COLOR_DIAGNOSTICS ON)

if(NOT CMAKE_BUILD_TYPE)
	set(CMAKE_BUILD_TYPE Debug CACHE STRING "Debug or Release" FORCE)
endif()

# With Clang, link with lld when it's installed: it's faster than GNU ld and
# handles Clang's LTO objects without extra plugins.
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
	include(CheckLinkerFlag)
	check_linker_flag(CXX "-fuse-ld=lld" GAME_HAVE_LLD)
	if(GAME_HAVE_LLD)
		string(APPEND CMAKE_EXE_LINKER_FLAGS " -fuse-ld=lld")
		string(APPEND CMAKE_SHARED_LINKER_FLAGS " -fuse-ld=lld")
	endif()
endif()

# ---- Dependencies ------------------------------------------------------------
# Downloaded and built the first time you configure, into build/<preset>/_deps.
# SYSTEM: their headers don't trigger warnings in our code.

include(FetchContent)

# SDL3. An installed SDL3 package (3.2 or newer) is used if there is one;
# otherwise SDL is built from source, statically. Building it needs the X11
# and/or Wayland development packages, see docs/README-linux.md in SDL.
set(SDL_SHARED OFF CACHE BOOL "")
set(SDL_STATIC ON CACHE BOOL "")
set(SDL_TEST_LIBRARY OFF CACHE BOOL "")
set(SDL_EXAMPLES OFF CACHE BOOL "")
FetchContent_Declare(SDL3
	URL https://github.com/libsdl-org/SDL/releases/download/release-3.4.22/SDL3-3.4.22.tar.gz
	URL_HASH SHA256=60311d7eb782ba4db8dcf29c01c25e04071973a464a31dd96016dcdbe3ec9427
	DOWNLOAD_EXTRACT_TIMESTAMP TRUE
	SYSTEM
	FIND_PACKAGE_ARGS 3.2 CONFIG)

# GLM, header-only.
set(GLM_BUILD_LIBRARY OFF CACHE BOOL "")
set(GLM_BUILD_TESTS OFF CACHE BOOL "")
set(GLM_BUILD_INSTALL OFF CACHE BOOL "")
FetchContent_Declare(glm
	URL https://github.com/g-truc/glm/archive/refs/tags/1.0.3.tar.gz
	URL_HASH SHA256=6775e47231a446fd086d660ecc18bcd076531cfedd912fbd66e576b118607001
	DOWNLOAD_EXTRACT_TIMESTAMP TRUE
	SYSTEM)

# Jolt Physics. Its CMake project lives in the Build/ subfolder.
# Note: Jolt enables AVX2 by default (USE_AVX2) and passes it on to the game,
# so the binary needs a CPU from ~2013 or later.
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
	set(USE_ASSERTS ON CACHE BOOL "")
endif()
set(ENABLE_ALL_WARNINGS OFF CACHE BOOL "") # otherwise Jolt builds with -Werror
set(ENABLE_INSTALL OFF CACHE BOOL "")
set(JPH_USE_VK OFF CACHE BOOL "") # GPU compute backends, not needed
set(JPH_USE_DX12 OFF CACHE BOOL "")
set(JPH_USE_MTL OFF CACHE BOOL "")
set(JPH_USE_CPU_COMPUTE OFF CACHE BOOL "")
FetchContent_Declare(JoltPhysics
	URL https://github.com/jrouwe/JoltPhysics/archive/refs/tags/v5.7.0.tar.gz
	URL_HASH SHA256=9a0a405f2375dc4bd9f72486c56e1cbc7794c6a62e42fc48fadea45dfc93dacc
	DOWNLOAD_EXTRACT_TIMESTAMP TRUE
	SOURCE_SUBDIR Build
	SYSTEM)

FetchContent_MakeAvailable(SDL3 glm JoltPhysics)

# glad: OpenGL 4.6 core function loader, generated with glad2 and kept in the
# repo (third_party/glad), so no generator is needed at build time.
add_library(glad STATIC third_party/glad/src/gl.c)
target_include_directories(glad SYSTEM PUBLIC third_party/glad/include)

# ---- Game --------------------------------------------------------------------
# Every .cpp/.h under src/ is part of the game. CONFIGURE_DEPENDS makes the
# build notice new or deleted files without re-running CMake by hand.

file(GLOB_RECURSE GAME_SOURCES CONFIGURE_DEPENDS
	"${CMAKE_SOURCE_DIR}/src/*.cpp"
	"${CMAKE_SOURCE_DIR}/src/*.h")

add_executable(game ${GAME_SOURCES})
target_include_directories(game PRIVATE src)
target_link_libraries(game PRIVATE SDL3::SDL3 glm::glm Jolt glad)

target_compile_options(game PRIVATE
	-Wall -Wextra
	$<$<CONFIG:Debug>:-O0 -g>) # Release uses CMake's default: -O3 -DNDEBUG

# Link-time optimization in Release, so the optimizer can inline across .cpp
# files. Debug builds skip it: it slows linking and gets in the debugger's way.
include(CheckIPOSupported)
check_ipo_supported(RESULT GAME_LTO_SUPPORTED OUTPUT GAME_LTO_ERROR LANGUAGES C CXX)
if(GAME_LTO_SUPPORTED)
	set_target_properties(game glad PROPERTIES INTERPROCEDURAL_OPTIMIZATION_RELEASE ON)
else()
	message(WARNING "LTO isn't available, Release builds won't use it:\n${GAME_LTO_ERROR}")
endif()
