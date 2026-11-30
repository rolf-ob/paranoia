#include <iostream>
#include <stdexcept>
#include <algorithm>

#include "game.h"
#include "camera.h"
#include "constants.h"
#include "hex_map.h"

#include "graphics.h"
#include "graphics/renderer.h"
#include "graphics/shader.h"
#include "graphics/texture.h"
#include "graphics/vertex_array.h"
#include "graphics/vertex_buffer.h"
#include "graphics/index_buffer.h"

void Game::framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    auto* game = static_cast<Game*>(glfwGetWindowUserPointer(window));
    if (game)
        game->resize(width, height);
}

void Game::resize(int width, int height) {
    if (width == 0 || height == 0)
        return;
    
    glViewport(0, 0, width, height);
    m_proj = glm::ortho(0.0f, static_cast<float>(width), 0.0f, static_cast<float>(height), -1.0f, 1.0f);
}

void Game::scroll_callback(GLFWwindow *window, double x_offset, double y_offset) {
    auto* game = static_cast<Game*>(glfwGetWindowUserPointer(window));
    if (game)
        game->on_scroll(y_offset);
}

void Game::on_scroll(double yoffset) {
    double mouse_x, mouse_y;
    glfwGetCursorPos(m_window, &mouse_x, &mouse_y);

    int width, height, fb_width, fb_height;
    glfwGetWindowSize(m_window, &width, &height);
    glfwGetFramebufferSize(m_window, &fb_width, &fb_height);

    float px = static_cast<float>(mouse_x * fb_width / width);
    float py = static_cast<float>(fb_height - mouse_y * fb_height / height);

    zoom_at(px, py, static_cast<float>(yoffset));
}

void Game::zoom_at(float px, float py, float notches) {
    float old_zoom = m_camera.zoom;
    float new_zoom = std::clamp(old_zoom * std::pow(1.1f, notches), consts::MIN_ZOOM, consts::MAX_ZOOM);

    m_camera.x += px * (1.0f / old_zoom - 1.0f / new_zoom);
    m_camera.y += py * (1.0f / old_zoom - 1.0f / new_zoom);
    m_camera.zoom = new_zoom;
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

    glfwSetScrollCallback(m_window, scroll_callback);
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