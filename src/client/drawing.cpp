#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"

#include "game_client.h"
#include "constants.h"
#include "../game/hex_map.h"
#include "../game/hex_grid.h"

#include "../graphics/renderer.h"
#include "../graphics/shader.h"
#include "../graphics/texture.h"
#include "../graphics/vertex_array.h"
#include "../graphics/vertex_buffer.h"
#include "../graphics/vertex_buffer_layout.h"
#include "../graphics/index_buffer.h"

void GameClient::init_drawing()
{
    glClearColor(0.2f, 0.2f, 0.2f, 1.0f);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    float fbw = static_cast<float>(m_fb_width);
    float fbh = static_cast<float>(m_fb_height);
    m_proj = glm::ortho(
        -fbw / 2, fbw / 2,
        -fbh / 2, fbh / 2,
        -1.0f, 1.0f
    );
    m_model = glm::translate(glm::mat4(1.0f), glm::vec3(0, 0, 0));

    m_vertices.reserve(consts::MAX_BATCH_TILES * consts::VERTICES_PER_TILE * consts::FLOATS_PER_VERTEX);
    m_indices.reserve(consts::MAX_BATCH_TILES * consts::INDICES_PER_TILE);

    m_renderer = std::make_unique<Renderer>();
    m_shader = std::make_unique<Shader>(RES_DIR "shaders/basic.shader");

    int samplers[consts::MAX_TEXTURE_SLOTS] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
    m_shader->bind();
    m_shader->set_uniform_1iv("u_textures", consts::MAX_TEXTURE_SLOTS, samplers);
    
    m_textures[0] = std::make_unique<Texture>(RES_DIR "textures/tile.png");
    m_textures[1] = std::make_unique<Texture>(RES_DIR "textures/tile_dark.png");
    m_textures[2] = std::make_unique<Texture>(RES_DIR "textures/tile_hovered.png");
    m_textures[3] = std::make_unique<Texture>(RES_DIR "textures/tile_dark_hovered.png");
    m_textures[4] = std::make_unique<Texture>(RES_DIR "textures/tile_selected.png");
    m_textures[5] = std::make_unique<Texture>(RES_DIR "textures/tile_dark_selected.png");
    m_textures[6] = std::make_unique<Texture>(RES_DIR "textures/catboom.png");

    m_va = std::make_unique<VertexArray>();
    m_vb = std::make_unique<VertexBuffer>(consts::VERTEX_BUFFER_CAPACITY);
    VertexBufferLayout layout;

    layout.push<float>(2);
    layout.push<float>(2);
    layout.push<float>(1);
    m_va->add_buffer(*m_vb, layout);
    m_ib = std::make_unique<IndexBuffer>(consts::INDEX_BUFFER_CAPACITY);
}

void GameClient::cleanup_drawing()
{
    m_renderer.reset();
    m_shader.reset();

    for (unsigned int i = 0; i < consts::MAX_TEXTURE_SLOTS; i++)
        m_textures[i].reset();

    m_va.reset();
    m_vb.reset();
    m_ib.reset();
}

void GameClient::draw()
{
    m_renderer->clear();
    
    m_view =
        glm::scale(glm::mat4(1.0f), glm::vec3(m_camera.zoom, m_camera.zoom, 1.0f)) *
        glm::translate(glm::mat4(1.0f), glm::vec3(-m_camera.x, -m_camera.y, 0));
    m_mvp = m_proj * m_view * m_model;

    float view_left   = m_camera.x - m_fb_width  / 2 / m_camera.zoom;
    float view_right  = m_camera.x + m_fb_width  / 2 / m_camera.zoom;
    float view_bottom = m_camera.y - m_fb_height / 2 / m_camera.zoom;
    float view_top    = m_camera.y + m_fb_height / 2 / m_camera.zoom;

    HexCoord player_pos{0, 0};
    auto iter = m_state.players.find(0);
    if (iter != m_state.players.end())
        player_pos = iter->second.get_position();

    for (const auto& [coord, tile] : m_state.map.get_tiles())
    {
        glm::vec2 center = hex_to_world(coord, consts::TILE_SIZE);
        glm::vec2 size{consts::TILE_SIZE, consts::TILE_SIZE};

        if (is_tile_visible(center, view_left, view_right, view_bottom, view_top))
        {
            unsigned int texture_id;

            if (m_selected_tile.has_value() && *m_selected_tile == coord) {
                texture_id = get_distance(coord, player_pos) <= 2 ? TILE_SELECTED   :TILE_DARK_SELECTED;
            }
            else if (m_hovered_tile.has_value() && *m_hovered_tile == coord) {
                texture_id = get_distance(coord, player_pos) <= 2 ? TILE_HOVERED    :TILE_DARK_HOVERED;
            }
            else {
                texture_id = get_distance(coord, player_pos) <= 2 ? TILE            :TILE_DARK;
            };

            add_textured_quad(center, size, m_textures[texture_id].get());
        }
    }

    for (const auto& [id, player] : m_state.players)
    {
        glm::vec2 center = hex_to_world(player.get_position(), consts::TILE_SIZE);
        glm::vec2 size{consts::TILE_SIZE, consts::TILE_SIZE};

        add_textured_quad(center, size, m_textures[PLAYER].get());
    }

    flush();
}