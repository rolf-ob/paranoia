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
    m_width = static_cast<float>(width);
    m_height = static_cast<float>(height);
    m_proj = glm::ortho(-m_width / 2, m_width / 2, -m_height / 2, m_height / 2, -1.0f, 1.0f);
}

void Game::scroll_callback(GLFWwindow *window, double x_offset, double y_offset) {
    auto* game = static_cast<Game*>(glfwGetWindowUserPointer(window));
    if (game)
        game->on_scroll(y_offset);
}

void Game::on_scroll(double yoffset) {
    double mouse_x, mouse_y;
    glfwGetCursorPos(m_window, &mouse_x, &mouse_y);

    int fb_width, fb_height;
    glfwGetFramebufferSize(m_window, &fb_width, &fb_height);

    float px = static_cast<float>(mouse_x * fb_width / m_width - m_width / 2);
    float py = static_cast<float>(fb_height - mouse_y * fb_height / m_height - m_height / 2);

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

    m_map.generate(40);

    init_drawing();
}

Game::~Game() {
    cleanup_drawing();
    glfwTerminate();
}

unsigned int Game::get_texture_slot(const Texture* texture) {
    unsigned int id = texture->get_renderer_id();

    auto iter = std::find_if(
        m_batch_textures.begin(),
        m_batch_textures.end(),
        [id](const Texture* t) {
            return t->get_renderer_id() == id;
        }
    );
    if (iter != m_batch_textures.end())
        return static_cast<unsigned int>(iter - m_batch_textures.begin());
    
    if (m_batch_textures.size() >= consts::MAX_TEXTURE_SLOTS) {
        flush();
    }

    auto new_slot = static_cast<unsigned int>(m_batch_textures.size());
    
    m_batch_textures.push_back(texture);
    texture->bind(new_slot);
    
    return new_slot;
}

void Game::add_tile(glm::vec2 center, const Texture* texture) {
    if (m_vertex_count + consts::VERTICES_PER_TILE > consts::MAX_BATCH_TILES * consts::VERTICES_PER_TILE)
        flush();

    unsigned int texture_slot = (get_texture_slot(texture));
    auto quad = get_hex_quad_vertices(center, consts::TILE_SIZE, static_cast<float>(texture_slot));

    for (const TileVertex& vertex : quad) {
        m_vertices.push_back(vertex.position.x);
        m_vertices.push_back(vertex.position.y);

        m_vertices.push_back(vertex.texCoord.x);
        m_vertices.push_back(vertex.texCoord.y);

        m_vertices.push_back(vertex.texture_id);
    }

    for (int i : {0,1,2, 0,2,3}) {
        m_indices.push_back(m_vertex_count + i);
    }
    m_vertex_count += consts::VERTICES_PER_TILE;
}

bool Game::is_tile_visible(glm::vec2 center, float view_left, float view_right, float view_bottom, float view_top) {
    float half_width = glm::sqrt(3.0f) * consts::TILE_SIZE / 2.0f;
    float half_height = consts::TILE_SIZE;

    float tile_left   = center.x - half_width;
    float tile_right  = center.x + half_width;
    float tile_bottom = center.y - half_height;
    float tile_top    = center.y + half_height;

    return !(
        tile_right  <= view_left   ||
        tile_left   >= view_right  ||
        tile_top    <= view_bottom ||
        tile_bottom >= view_top
    );
}

void Game::flush() {
    if (m_vertices.empty())
        return;

    m_va->bind();
    m_vb->update(m_vertices.data(), static_cast<unsigned int>(m_vertices.size() * sizeof(float)));
    m_ib->update(m_indices.data(), static_cast<unsigned int>(m_indices.size()));

    for (unsigned int i = 0; i < m_batch_textures.size(); i++) {
        m_batch_textures[i]->bind(i);
    }

    m_shader->bind();
    m_shader->set_uniform_mat4f("u_mvp", m_mvp);

    m_renderer->draw(*m_va, *m_ib, *m_shader);

    m_vertices.clear();
    m_indices.clear();
    m_batch_textures.clear();
    m_vertex_count = 0;
}

void Game::run() {
    m_last_frame = glfwGetTime();

    while (!glfwWindowShouldClose(m_window)) {
        double current_frame = glfwGetTime();
        m_delta_time_seconds = std::min(static_cast<float>(current_frame - m_last_frame), 0.1f);;
        m_last_frame = current_frame;

        glfwPollEvents();
        
        handle_input();
        update();
        draw();

        glfwSwapBuffers(m_window);
    }
}