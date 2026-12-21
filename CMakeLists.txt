cmake_minimum_required(VERSION 3.20)

project(Zepplin LANGUAGES CXX)

option(ZEPPLIN_BUILD_SHARED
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
        PRIVATE ZEPPLIN_BUILD ZEPPLIN_SHARED
        INTERFACE ZEPPLIN_SHARED
    )
    set_target_properties(Zepplin PROPERTIES
    EXPORT_NAME Zepplin
)
else()
    add_library(Zepplin STATIC
    ${ZEPPLIN_SOURCES}
    )
    set_target_properties(Zepplin PROPERTIES
    EXPORT_NAME Zepplin
)
endif()



target_compile_features(Zepplin
    PUBLIC cxx_std_20
)

set_target_properties(Zepplin PROPERTIES
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

target_include_directories(Zepplin PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

add_executable(game
    tests/main.cpp
)

target_link_libraries(game
    PRIVATE Zepplin
)

install(TARGETS Zepplin
    EXPORT ZepplinTargets
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    INCLUDES DESTINATION include
)


install(DIRECTORY include/
    DESTINATION include
)

install(EXPORT ZepplinTargets
    FILE ZepplinTargets.cmake
    NAMESPACE Zepplin::
    DESTINATION lib/cmake/Zepplin
)
include(CMakePackageConfigHelpers)

configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/ZepplinConfig.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/ZepplinConfig.cmake"
    INSTALL_DESTINATION lib/cmake/Zepplin
)

install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/ZepplinConfig.cmake"
    DESTINATION lib/cmake/Zepplin
)