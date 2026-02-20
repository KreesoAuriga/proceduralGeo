# Setup
cmake_minimum_required(VERSION 3.29)
project(Physics_Simulator)
set(CMAKE_CXX_STANDARD 20)

# Main Files
include_directories(
        source/main
        source/opengl
        source/system
        source/objects
        ${CMAKE_CURRENT_SOURCE_DIR}/libraries/glm-1.0.1-light
        ${CMAKE_CURRENT_SOURCE_DIR}/libraries/stb-master
)
add_executable(Physics_Simulator
        source/main/main.cpp
        source/opengl/GLBuffer.cpp
        source/system/SystemWindow.cpp
        source/system/keyboardInput.cpp
        source/system/mouseInput.cpp
        source/opengl/VertexBufferLayout.cpp
        source/opengl/VertexArray.cpp
        source/opengl/Shader.cpp
        source/opengl/ShaderProgram.cpp
        source/objects/RenderableObject.cpp
        source/system/windowInput.cpp
        source/system/systemVariables.cpp
        source/main/common.cpp
        source/objects/Material.cpp
        source/opengl/Texture.cpp
        source/objects/PhysicsObject.cpp
)

# Define the resource directory path
set(RESOURCE_DIR "${CMAKE_SOURCE_DIR}/resources/")

# Add it as a compile definition
target_compile_definitions(Physics_Simulator PRIVATE 
    Resource_Directory="${RESOURCE_DIR}"
)

# Pre-Compile Definitions
target_compile_definitions(Physics_Simulator PRIVATE GLEW_STATIC)

# Static Libraries
include_directories(
        libraries/GLFW/include
        libraries/GLEW/include)

if(WIN32)
    # Windows libraries
    target_link_libraries(Physics_Simulator PRIVATE
            ${CMAKE_SOURCE_DIR}/libraries/GLFW/lib/glfw3.lib
            ${CMAKE_SOURCE_DIR}/libraries/GLEW/lib/glew32s.lib
            opengl32
    )
else()
target_link_libraries(Physics_Simulator PRIVATE
        ${CMAKE_SOURCE_DIR}/libraries/GLFW/lib/libglfw3.a
        ${CMAKE_SOURCE_DIR}/libraries/GLEW/lib/libGLEW.a
        X11 GL
)
endif()

# Uncomment for Release Build
# target_compile_definitions(Physics_Simulator PRIVATE NDEBUG)