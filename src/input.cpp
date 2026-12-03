#include <iostream>

#include "game.h"
#include "graphics.h"
#include "constants.h"

void Game::handle_input() {
    if (glfwGetKey(m_window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(m_window, true);
    
    if (glfwGetKey(m_window, GLFW_KEY_A) == GLFW_PRESS)
        m_camera.x -= consts::CAMERA_SPEED / m_camera.zoom * m_delta_time_seconds;
    if (glfwGetKey(m_window, GLFW_KEY_D) == GLFW_PRESS)
        m_camera.x += consts::CAMERA_SPEED / m_camera.zoom * m_delta_time_seconds;
    
    if (glfwGetKey(m_window, GLFW_KEY_S) == GLFW_PRESS)
        m_camera.y -= consts::CAMERA_SPEED / m_camera.zoom * m_delta_time_seconds;
    if (glfwGetKey(m_window, GLFW_KEY_W) == GLFW_PRESS)
        m_camera.y += consts::CAMERA_SPEED / m_camera.zoom * m_delta_time_seconds;
}