cmake_minimum_required(VERSION 3.14)
project(Paranoia)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)

include(FetchContent)
FetchContent_Declare(glfw

    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG        3.4
)
FetchContent_MakeAvailable(glfw)

#Game logic library

add_library(game_logic

    src/game/game_controller.cpp
    src/game/hex_map.cpp
    src/game/action_handler.cpp
)
target_include_directories(game_logic PUBLIC src include)

#Main client-side game

add_executable(Paranoia WIN32

    include/glad.c
    include/stb_image/stb_image.cpp

    src/main.cpp

    src/client/game_client.cpp
    src/client/input.cpp
    src/client/physics.cpp
    src/client/drawing.cpp
    
    src/graphics/renderer.cpp
    src/graphics/shader.cpp
    src/graphics/texture.cpp
    src/graphics/vertex_array.cpp
    src/graphics/vertex_buffer.cpp
    src/graphics/index_buffer.cpp
)
target_include_directories(Paranoia PRIVATE src include)

target_link_libraries(Paranoia PRIVATE
    game_logic
    glfw
    OpenGL::GL
)

target_compile_definitions(Paranoia PRIVATE
    RES_DIR="${CMAKE_CURRENT_SOURCE_DIR}/res/"
)

#Tests

include(CTest)

if(BUILD_TESTING)
    add_executable(paranoia_tests
        src/tests/game_tests.cpp
    )

    target_link_libraries(paranoia_tests PRIVATE game_logic)

    add_test(NAME GameTests COMMAND paranoia_tests)
endif()

#Packaging

set(CPACK_PACKAGE_NAME "Paranoia")
set(CPACK_PACKAGE_VERSION_MAJOR "0")
set(CPACK_PACKAGE_VERSION_MINOR "3")
set(CPACK_PACKAGE_VERSION_PATCH "0")
set(CPACK_GENERATOR "NSIS")
set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE.txt")

install(TARGETS Paranoia RUNTIME DESTINATION bin)
install(DIRECTORY res/ DESTINATION bin/res)

include(CPack)