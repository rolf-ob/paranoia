cmake_minimum_required(VERSION 3.14)
project(Paranoia)

set(CMAKE_CXX_STANDARD 17)

find_package(OpenGL REQUIRED)

include(FetchContent)
FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG        3.4
)
FetchContent_MakeAvailable(glfw)

add_executable(
    Paranoia
    
    include/glad.c
    include/stb_image/stb_image.cpp

    src/main.cpp
    src/game.cpp
    src/input.cpp
    src/physics.cpp
    src/drawing.cpp

    src/hex_map.cpp
    src/action_handling.cpp
    
    src/graphics/renderer.cpp
    src/graphics/shader.cpp
    src/graphics/texture.cpp
    src/graphics/vertex_array.cpp
    src/graphics/vertex_buffer.cpp
    src/graphics/index_buffer.cpp
)

target_include_directories(Paranoia PRIVATE src include)
target_link_libraries(Paranoia PRIVATE glfw OpenGL::GL)
target_compile_definitions(Paranoia PRIVATE RES_DIR="${CMAKE_CURRENT_SOURCE_DIR}/res/")

set(CPACK_PACKAGE_NAME "Paranoia")
set(CPACK_PACKAGE_VERSION_MAJOR "0")
set(CPACK_PACKAGE_VERSION_MINOR "1")
set(CPACK_PACKAGE_VERSION_PATCH "0")
set(CPACK_GENERATOR "NSIS")
set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE.txt")
install(TARGETS Paranoia RUNTIME DESTINATION bin)
install(DIRECTORY res/ DESTINATION bin/res)

include(CPack)