
cmake_minimum_required(VERSION 3.21)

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

# 使用内置的 stb 后端解码 PNG，无需额外的编解码库。
set(BUILD_SHARED_LIBS ${SDL3_BUILD_SHARED})
set(SDLIMAGE_SAMPLES OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_TESTS OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_VENDORED OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_BACKEND_STB ON CACHE BOOL "" FORCE)
set(SDLIMAGE_PNG ON CACHE BOOL "" FORCE)
set(SDLIMAGE_AVIF OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_TIF OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_WEBP OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    SDL3_image
    GIT_REPOSITORY https://github.com/libsdl-org/SDL_image.git
    GIT_TAG release-3.2.4
    GIT_SHALLOW TRUE
    GIT_SUBMODULES ""
)

FetchContent_MakeAvailable(SDL3_image)

# SDL_ttf 的字体解析依赖使用随源码提供的版本，避免要求用户安装 FreeType。
set(SDLTTF_VENDORED ON CACHE BOOL "" FORCE)
set(SDLTTF_SAMPLES OFF CACHE BOOL "" FORCE)
set(SDLTTF_HARFBUZZ OFF CACHE BOOL "" FORCE)
set(SDLTTF_PLUTOSVG OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    SDL3_ttf
    GIT_REPOSITORY https://github.com/libsdl-org/SDL_ttf.git
    GIT_TAG release-3.2.2
    GIT_SHALLOW TRUE
    GIT_SUBMODULES external/freetype
    GIT_SUBMODULES_RECURSE OFF
)

FetchContent_MakeAvailable(SDL3_ttf)

# ============================================================
# Zepplin 配置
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

# MSVC 统一使用 UTF-8，避免中文注释被系统默认编码误读。
if(MSVC)
    target_compile_options(Zepplin PUBLIC /utf-8)
endif()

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
    PRIVATE SDL3_image::SDL3_image SDL3_ttf::SDL3_ttf
)

# ============================================================
# 游戏测试程序
# ============================================================

add_executable(game
    tests/main.cpp
)

target_link_libraries(game
    PRIVATE
        Zepplin
        SDL3::SDL3
)

# 将示例资源复制到可执行文件旁，避免依赖当前工作目录。
function(zepplin_copy_test_assets target)
    add_custom_command(TARGET ${target} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/assets"
            "$<TARGET_FILE_DIR:${target}>/assets"
    )
endfunction()

zepplin_copy_test_assets(game)

include(CTest)

if(BUILD_TESTING)
    add_executable(font_tests tests/FontTests.cpp)
    target_link_libraries(font_tests PRIVATE Zepplin)
    # 不把系统字体复制进项目；也可以通过 -DZEPPLIN_TEST_FONT=... 指定字体。
    find_file(ZEPPLIN_TEST_FONT
        NAMES arial.ttf DejaVuSans.ttf LiberationSans-Regular.ttf
        PATHS "$ENV{WINDIR}/Fonts"
              /usr/share/fonts/truetype/dejavu
              /usr/share/fonts/truetype/liberation2
              /Library/Fonts /System/Library/Fonts/Supplemental
    )
    add_test(NAME font_tests COMMAND font_tests "${ZEPPLIN_TEST_FONT}")
    set_tests_properties(font_tests PROPERTIES SKIP_RETURN_CODE 77)
endif()

# 自动部署字体库及其运行时依赖，也支持共享 Zepplin。
if(WIN32)
    set(ZEPPLIN_RUNTIME_TARGETS game)
    if(BUILD_TESTING)
        list(APPEND ZEPPLIN_RUNTIME_TARGETS font_tests)
    endif()
    foreach(target IN LISTS ZEPPLIN_RUNTIME_TARGETS)
        add_custom_command(TARGET ${target} POST_BUILD
            COMMAND ${CMAKE_COMMAND}
                "-DDESTINATION=$<TARGET_FILE_DIR:${target}>"
                "-DRUNTIME_DLLS=$<TARGET_RUNTIME_DLLS:${target}>"
                -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/CopyRuntimeDlls.cmake"
            VERBATIM
        )
    endforeach()
endif()


# ============================================================
# 运行时动态库部署
# ============================================================

if(WIN32 AND SDL3_BUILD_SHARED)
    add_custom_command(TARGET game POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "$<TARGET_FILE:SDL3-shared>"
            "$<TARGET_FILE_DIR:game>"
    )
endif()

include(GNUInstallDirs)

if(WIN32 AND TARGET SDL3_image-shared)
    add_custom_command(TARGET game POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "$<TARGET_FILE:SDL3_image-shared>"
            "$<TARGET_FILE_DIR:game>"
    )
endif()

install(TARGETS Zepplin
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/include/"
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)
