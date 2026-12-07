#include <algorithm>

#include "game.h"
#include "player.h"
#include "hex_grid.h"
#include "graphics.h"
#include "constants.h"

void Game::handle_input()
{
    if (glfwGetKey(m_window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(m_window, true);
    
    float movement = consts::CAMERA_SPEED / m_camera.zoom * m_delta_time_seconds;
    
    if (glfwGetKey(m_window, GLFW_KEY_A) == GLFW_PRESS)
        m_camera.x -= movement;
    if (glfwGetKey(m_window, GLFW_KEY_D) == GLFW_PRESS)
        m_camera.x += movement;
    if (glfwGetKey(m_window, GLFW_KEY_S) == GLFW_PRESS)
        m_camera.y -= movement;
    if (glfwGetKey(m_window, GLFW_KEY_W) == GLFW_PRESS)
        m_camera.y += movement;
}

void Game::scroll_callback(GLFWwindow *window, double x_offset, double y_offset)
{
    auto* game = static_cast<Game*>(glfwGetWindowUserPointer(window));
    if (game)
        game->on_scroll(y_offset);
}

void Game::on_scroll(double y_offset)
{
    double mouse_x, mouse_y;
    glfwGetCursorPos(m_window, &mouse_x, &mouse_y);

    glm::vec2 mouse = {
         mouse_x * m_fb_width  / m_w_width  - m_fb_width  / 2,
        -mouse_y * m_fb_height / m_w_height + m_fb_height / 2
    };

    zoom_at(mouse.x, mouse.y, static_cast<float>(y_offset));
}

void Game::zoom_at(float px, float py, float notches)
{
    float old_zoom = m_camera.zoom;
    float new_zoom = std::clamp(old_zoom * std::pow(1.1f, notches), consts::MIN_ZOOM, consts::MAX_ZOOM);

    float zoom_multiplier = 1.0f / old_zoom - 1.0f / new_zoom;
    m_camera.x += px * zoom_multiplier;
    m_camera.y += py * zoom_multiplier;
    m_camera.zoom = new_zoom;
}

void Game::mouse_button_callback(GLFWwindow* window, int button, int action, int mods)
{
    auto* game = static_cast<Game*>(glfwGetWindowUserPointer(window));
    if (game)
        game->on_mouse(button, action, mods);
}

void Game::on_mouse(int button, int action, int mods)
{
    if (action != GLFW_PRESS)
        return;
    
    if (button == GLFW_MOUSE_BUTTON_LEFT) {
        SelectTileAction select_action{m_hovered_tile};
        handle_action(select_action);
        return;
    }

    if (button == GLFW_MOUSE_BUTTON_RIGHT) {
        MovePlayerAction move_action{0, *m_hovered_tile};
        handle_action(move_action);
        return;
    }
}