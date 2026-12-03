cmake_minimum_required(VERSION 3.16)
project(spinning-shapes)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(vendored/sdl EXCLUDE_FROM_ALL)
add_subdirectory(vendored/glm EXCLUDE_FROM_ALL)

add_executable(spinning-shapes 
    vendored/glad/src/glad.c
    src/main.cpp
    
    src/core/defs.h

    src/core/ecs.hpp
    src/core/systemmanager.hpp
    src/core/componentmanager.hpp
    src/core/componentarray.hpp
    src/core/components.h
    src/core/entityhandler.h
    src/core/entityhandler.cpp

    src/core/input.h
    src/core/input.cpp

    src/rendering/loadshader.h
    src/rendering/loadshader.cpp

    # src/rendering/mesh.h
    # src/rendering/mesh.cpp
    src/rendering/procmesh.h
    src/rendering/procmesh.cpp

    src/systems/renderersystem.h
    src/systems/renderersystem.cpp
)

target_include_directories(spinning-shapes PRIVATE
    vendored/glad/include
    vendored/json/include
)

# link exec to libraries
target_link_libraries(spinning-shapes PRIVATE SDL2::SDL2main)
target_link_libraries(spinning-shapes PRIVATE SDL2::SDL2)

target_link_libraries(spinning-shapes PRIVATE glm::glm)