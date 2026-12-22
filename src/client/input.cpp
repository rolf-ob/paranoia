#include <algorithm>
#include <iostream>

#include "game_client.h"
#include "graphics.h"
#include "../game/player.h"
#include "../game/hex_grid.h"
#include "constants.h"

void GameClient::handle_input()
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

void GameClient::scroll_callback(GLFWwindow *window, double x_offset, double y_offset)
{
    auto* game_client = static_cast<GameClient*>(glfwGetWindowUserPointer(window));
    if (game_client)
        game_client->on_scroll(y_offset);
}

void GameClient::on_scroll(double y_offset)
{
    double mouse_x, mouse_y;
    glfwGetCursorPos(m_window, &mouse_x, &mouse_y);

    glm::vec2 mouse = {
         mouse_x * m_fb_width  / m_w_width  - m_fb_width  / 2,
        -mouse_y * m_fb_height / m_w_height + m_fb_height / 2
    };

    zoom_at(mouse.x, mouse.y, static_cast<float>(y_offset));
}

void GameClient::zoom_at(float px, float py, float notches)
{
    float old_zoom = m_camera.zoom;
    float new_zoom = std::clamp(old_zoom * std::pow(1.1f, notches), consts::MIN_ZOOM, consts::MAX_ZOOM);

    float zoom_multiplier = 1.0f / old_zoom - 1.0f / new_zoom;
    m_camera.x += px * zoom_multiplier;
    m_camera.y += py * zoom_multiplier;
    m_camera.zoom = new_zoom;
}

void GameClient::mouse_button_callback(GLFWwindow* window, int button, int action, int mods)
{
    auto* game_client = static_cast<GameClient*>(glfwGetWindowUserPointer(window));
    if (game_client)
        game_client->on_mouse(button, action, mods);
}

void GameClient::on_mouse(int button, int action, int mods)
{
    if (action != GLFW_PRESS)
        return;
    
    if (button == GLFW_MOUSE_BUTTON_LEFT)
    {
        if (m_selected_tile == m_hovered_tile) {
            m_selected_tile.reset();
        } else {
            m_selected_tile = m_hovered_tile;
        }
        return;
    }

    if (button == GLFW_MOUSE_BUTTON_RIGHT)
    {
        if (!m_hovered_tile.has_value())
            return;

        MovePlayerAction move_action{0, *m_hovered_tile};
        m_action_handler.handle_move_player_action(m_state, move_action);
        return;
    }
}