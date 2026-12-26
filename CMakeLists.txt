
cmake_minimum_required(VERSION 3.20)

project(Zepplin LANGUAGES C CXX)

# ============================================================
# SDL3
# ============================================================
  
include(FetchContent)

option(
    SDL3_BUILD_SHARED
    "Build SDL3 as a shared library (OFF builds it statically into Zepplin)"
    ON
)

set(SDL_SHARED ${SDL3_BUILD_SHARED} CACHE BOOL "Build SDL3 shared library" FORCE)
if(SDL3_BUILD_SHARED)
    set(SDL_STATIC OFF CACHE BOOL "Build SDL3 static library" FORCE)
else()
    set(SDL_STATIC ON CACHE BOOL "Build SDL3 static library" FORCE)
endif()
set(SDL_TESTS OFF CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG release-3.4.18
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(SDL3)

# ============================================================
# Zepplin Configuration
# ============================================================

option(
    ZEPPLIN_BUILD_SHARED
    "Build Zepplin as a shared library"
    OFF
)

file(GLOB_RECURSE ZEPPLIN_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

if(ZEPPLIN_BUILD_SHARED)
    add_library(Zepplin SHARED
        ${ZEPPLIN_SOURCES}
    )

    target_compile_definitions(Zepplin
        PRIVATE
            ZEPPLIN_BUILD
            ZEPPLIN_SHARED
        INTERFACE
            ZEPPLIN_SHARED
    )
else()
    add_library(Zepplin STATIC
        ${ZEPPLIN_SOURCES}
    )
endif()

add_library(Zepplin::Zepplin ALIAS Zepplin)

target_compile_features(Zepplin
    PUBLIC cxx_std_20
)

set_target_properties(Zepplin PROPERTIES
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

target_include_directories(Zepplin
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(Zepplin
    PUBLIC SDL3::SDL3
)

# ============================================================
# Game Test Application
# ============================================================

add_executable(game
    tests/main.cpp
)

target_link_libraries(game
    PRIVATE
        Zepplin
        SDL3::SDL3
)

# ============================================================
# Runtime DLL Deployment
# ============================================================

if(WIN32 AND SDL3_BUILD_SHARED)
    add_custom_command(TARGET game POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "$<TARGET_FILE:SDL3-shared>"
            "$<TARGET_FILE_DIR:game>"
    )
endif()
