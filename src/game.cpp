#include <iostream>
#include <stdexcept>

#include "game.h"
#include "camera.h"
#include "graphics.h"
#include "graphics/renderer.h"
#include "graphics/shader.h"
#include "graphics/texture.h"
#include "graphics/vertex_array.h"
#include "graphics/vertex_buffer.h"
#include "graphics/index_buffer.h"
#include "constants.h"

void Game::resize(int width, int height) {
    if (width == 0 || height == 0)
        return;
    
    glViewport(0, 0, width, height);
    m_proj = glm::ortho(0.0f, static_cast<float>(width), 0.0f, static_cast<float>(height), -1.0f, 1.0f);
}

void Game::framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    auto* game = static_cast<Game*>(glfwGetWindowUserPointer(window));
    if (game)
        game->resize(width, height);
}

Game::Game() {
    if (!glfwInit()) {
        throw std::runtime_error("Failed to initialize GLFW");
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    #ifdef __APPLE__
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    #endif

    m_window = glfwCreateWindow(consts::WIDTH, consts::HEIGHT, consts::TITLE, nullptr, nullptr);
    if (m_window == NULL) {
        glfwTerminate();
        throw std::runtime_error("Failed to create GLFW window");
    }
    glfwMakeContextCurrent(m_window);
    glfwSetWindowUserPointer(m_window, this);
    glfwSetFramebufferSizeCallback(m_window, framebuffer_size_callback);
    glfwSwapInterval(1);

    if (!gladLoadGL()) {
        glfwTerminate();
        throw std::runtime_error("Failed to initialize GLAD");
    }

    init_drawing();
}

Game::~Game() {
    cleanup_drawing();
    glfwTerminate();
}

void Game::run() {
    while (!glfwWindowShouldClose(m_window)) {
        glfwPollEvents();
        
        handle_input();
        update();
        draw();

        glfwSwapBuffers(m_window);
    }
}