cmake_minimum_required(VERSION 3.16)
project(InteriorDecorator LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

# OpenGL
set(OpenGL_GL_PREFERENCE GLVND)
find_package(OpenGL REQUIRED)

# GLAD (OpenGL 3.3 Core loader — works across macOS, Windows, Linux X11 & Wayland)
add_library(glad STATIC third_party/glad/src/gl.c)
target_include_directories(glad SYSTEM PUBLIC third_party/glad/include)

# GLFW (prefer system package, fall back to FetchContent)
find_package(glfw3 3.3 QUIET)
if(NOT glfw3_FOUND)
    message(STATUS "glfw3 not found locally — fetching GLFW 3.4 via FetchContent")
    set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(
        glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG 3.4
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(glfw)
endif()

# GLM (prefer system package, fall back to FetchContent)
find_package(glm QUIET)
if(NOT glm_FOUND)
    message(STATUS "glm not found locally — fetching GLM 1.0.1 via FetchContent")
    set(GLM_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(
        glm
        GIT_REPOSITORY https://github.com/g-truc/glm.git
        GIT_TAG 1.0.1
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(glm)
endif()

if(TARGET glm::glm)
    set(GLM_TARGET glm::glm)
elseif(TARGET glm::glm-header-only)
    set(GLM_TARGET glm::glm-header-only)
else()
    set(GLM_TARGET glm)
endif()

# Assimp (prefer system package, fall back to FetchContent with OBJ importer)
find_package(assimp QUIET)
if(NOT assimp_FOUND)
    message(STATUS "assimp not found locally — fetching Assimp 5.4.3 via FetchContent")
    set(ASSIMP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(ASSIMP_INSTALL OFF CACHE BOOL "" FORCE)
    set(ASSIMP_NO_EXPORT ON CACHE BOOL "" FORCE)
    set(ASSIMP_WARNINGS_AS_ERRORS OFF CACHE BOOL "" FORCE)
    set(ASSIMP_BUILD_ALL_IMPORTERS_BY_DEFAULT OFF CACHE BOOL "" FORCE)
    set(ASSIMP_BUILD_OBJ_IMPORTER ON CACHE BOOL "" FORCE)
    set(ASSIMP_BUILD_ZLIB ON CACHE BOOL "" FORCE)
    FetchContent_Declare(
        assimp
        GIT_REPOSITORY https://github.com/assimp/assimp.git
        GIT_TAG v5.4.3
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(assimp)
endif()

if(TARGET assimp::assimp)
    set(ASSIMP_TARGET assimp::assimp)
else()
    set(ASSIMP_TARGET assimp)
endif()

add_executable(Interior_decorator
    src/main.cpp
    src/Display.cpp
    src/Display.h
    src/file_loader.cpp
    src/file_loader.h
    src/Raw_Obj_Data.cpp
    src/Raw_Obj_Data.h
    src/PathUtils.cpp
    src/PathUtils.h
    src/Shader.cpp
    src/Shader.h
    src/shader_loader.cpp
    src/shader_loader.h
    src/Mesh.cpp
    src/Mesh.h
    src/Model.cpp
    src/Model.h
    src/Skybox.cpp
    src/Skybox.h
    src/controls.cpp
    src/controls.h
    src/control_camera.cpp
    src/control_camera.h
    src/control_objects.cpp
    src/control_objects.h
    src/Timer.cpp
    src/Timer.h
    src/img_load.cpp
    src/img_load.h
)

target_include_directories(Interior_decorator
    PRIVATE
        src
    SYSTEM PRIVATE
        third_party/stb
)

target_link_libraries(Interior_decorator
    PRIVATE
        OpenGL::GL
        glad
        glfw
        ${GLM_TARGET}
        ${ASSIMP_TARGET}
)

target_compile_definitions(Interior_decorator
    PRIVATE
        GLFW_INCLUDE_NONE
        GLM_ENABLE_EXPERIMENTAL
        PROJECT_ROOT_DIR="${CMAKE_SOURCE_DIR}"
        $<$<BOOL:${APPLE}>:GL_SILENCE_DEPRECATION>
        $<$<BOOL:${WIN32}>:_CRT_SECURE_NO_WARNINGS>
        $<$<BOOL:${WIN32}>:NOMINMAX>
)

if(MSVC)
    target_compile_options(Interior_decorator PRIVATE /W3)
else()
    target_compile_options(Interior_decorator PRIVATE -Wall -Wextra)
endif()

set_target_properties(Interior_decorator PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
)
