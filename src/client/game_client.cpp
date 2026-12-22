#include <iostream>
#include <algorithm>
#include <stdexcept>

#include "game_client.h"
#include "../game/hex_map.h"

#include "graphics.h"
#include "../graphics/renderer.h"
#include "../graphics/shader.h"
#include "../graphics/texture.h"
#include "../graphics/vertex_array.h"
#include "../graphics/vertex_buffer.h"
#include "../graphics/index_buffer.h"

void GameClient::framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    auto* game_client = static_cast<GameClient*>(glfwGetWindowUserPointer(window));
    if (game_client)
        game_client->resize(width, height);
}

void GameClient::resize(int width, int height)
{
    if (width == 0 || height == 0)
        return;
    
    m_fb_width  = width;
    m_fb_height = height;
    glViewport(0, 0, m_fb_width, m_fb_height);

    float fbw = static_cast<float>(m_fb_width);
    float fbh = static_cast<float>(m_fb_height);
    m_proj = glm::ortho(
        -fbw / 2, fbw / 2,
        -fbh / 2, fbh / 2,
        -1.0f, 1.0f
    );

    glfwGetWindowSize(m_window, &m_w_width, &m_w_height);
}

GameClient::GameClient()
{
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
    glfwGetFramebufferSize(m_window, &m_fb_width, &m_fb_height);

    glfwSetFramebufferSizeCallback(m_window, framebuffer_size_callback);
    glfwSetScrollCallback(m_window, scroll_callback);
    glfwSetMouseButtonCallback(m_window, mouse_button_callback);

    glfwSwapInterval(1);

    if (!gladLoadGL()) {
        glfwTerminate();
        throw std::runtime_error("Failed to initialize GLAD");
    }

    m_state.map.generate(10);
    m_state.players.emplace(0, Player(0, HexCoord{0, 0}));

    init_drawing();
}

GameClient::~GameClient()
{
    cleanup_drawing();
    glfwTerminate();
}

glm::vec2 GameClient::get_mouse_world_position()
{
    double mouse_x, mouse_y;
    glfwGetCursorPos(m_window, &mouse_x, &mouse_y);

    int fbx =  mouse_x * m_fb_width  / m_w_width;
    int fby = -mouse_y * m_fb_height / m_w_height;

    int screen_x = fbx - m_fb_width  / 2;
    int screen_y = fby + m_fb_height / 2;

    return {
        screen_x / m_camera.zoom + m_camera.x,
        screen_y / m_camera.zoom + m_camera.y
    };
}

unsigned int GameClient::get_texture_slot(const Texture* texture)
{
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
    
    if (m_batch_textures.size() >= consts::MAX_TEXTURE_SLOTS)
        flush();

    auto new_slot = static_cast<unsigned int>(m_batch_textures.size());
    
    m_batch_textures.push_back(texture);
    texture->bind(new_slot);
    
    return new_slot;
}

void GameClient::add_textured_quad(glm::vec2 center, glm::vec2 size, const Texture* texture)
{
    if (m_vertex_count + consts::VERTICES_PER_TILE > consts::MAX_BATCH_TILES * consts::VERTICES_PER_TILE)
        flush();

    unsigned int texture_slot = (get_texture_slot(texture));
    auto quad = get_hex_quad_vertices(center, size, static_cast<float>(texture_slot));

    for (const TileVertex& vertex : quad)
    {
        m_vertices.push_back(vertex.position.x);
        m_vertices.push_back(vertex.position.y);

        m_vertices.push_back(vertex.texCoord.x);
        m_vertices.push_back(vertex.texCoord.y);

        m_vertices.push_back(vertex.texture_id);
    }

    for (int i : {0,1,2, 0,2,3})
        m_indices.push_back(m_vertex_count + i);
    
    m_vertex_count += consts::VERTICES_PER_TILE;
}

bool GameClient::is_tile_visible(glm::vec2 center, float view_left, float view_right, float view_bottom, float view_top)
{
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

void GameClient::flush()
{
    if (m_vertices.empty())
        return;

    m_va->bind();
    m_vb->update(m_vertices.data(), static_cast<unsigned int>(m_vertices.size() * sizeof(float)));
    m_ib->update(m_indices.data(), static_cast<unsigned int>(m_indices.size()));

    for (unsigned int i = 0; i < m_batch_textures.size(); i++)
        m_batch_textures[i]->bind(i);

    m_shader->bind();
    m_shader->set_uniform_mat4f("u_mvp", m_mvp);

    m_renderer->draw(*m_va, *m_ib, *m_shader);

    m_vertices.clear();
    m_indices.clear();
    m_batch_textures.clear();
    m_vertex_count = 0;
}

void GameClient::run()
{
    m_last_frame = glfwGetTime();

    while (!glfwWindowShouldClose(m_window))
    {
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