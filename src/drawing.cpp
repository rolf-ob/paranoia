#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"

#include "game.h"
#include "constants.h"
#include "hex_map.h"
#include "hex_grid.h"

#include "graphics/renderer.h"
#include "graphics/shader.h"
#include "graphics/texture.h"
#include "graphics/vertex_array.h"
#include "graphics/vertex_buffer.h"
#include "graphics/vertex_buffer_layout.h"
#include "graphics/index_buffer.h"

void Game::init_drawing() {
    glClearColor(0.0f, 0.0f, 1.0f, 1.0f);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    HexMap map;
    map.generate(2);

    std::vector<float> vertices;
    std::vector<unsigned int> indices;

    vertices.reserve(map.get_count() * 4 * 4);
    indices.reserve(map.get_count() * 6);

    float size = consts::TILE_SIZE;
    unsigned int base = 0;

    for (const auto& [coord, tile] : map.get_tiles()) {
        glm::vec2 center = hex_to_world(coord, size);
        std::array<TileVertex, 4> quads = get_hex_quad_vertices(center, size);

        for (TileVertex vertex : quads) {
            vertices.push_back(vertex.position.x);
            vertices.push_back(vertex.position.y);
            vertices.push_back(vertex.texCoord.x);
            vertices.push_back(vertex.texCoord.y);
        }

        for (int i : {0,1,2, 0,2,3}) {
            indices.push_back(base + i);
        }
        base += 4;
    }

    m_renderer = std::make_unique<Renderer>();
    m_shader = std::make_unique<Shader>(RES_DIR "shaders/basic.shader");
    m_texture = std::make_unique<Texture>(RES_DIR "textures/tile.png");

    m_va = std::make_unique<VertexArray>();
    m_vb = std::make_unique<VertexBuffer>(vertices.data(), vertices.size() * sizeof(float));
    VertexBufferLayout layout;

    layout.push<float>(2);
    layout.push<float>(2);
    m_va->add_buffer(*m_vb, layout);
    m_ib = std::make_unique<IndexBuffer>(indices.data(), indices.size());

    m_proj = glm::ortho(0.0f, consts::WIDTH, 0.0f, consts::HEIGHT, -1.0f, 1.0f);
    m_model = glm::translate(glm::mat4(1.0f), glm::vec3(0, 0, 0));
}

void Game::cleanup_drawing() {
    m_renderer.reset();
    m_shader.reset();
    m_texture.reset();
    m_va.reset();
    m_vb.reset();
    m_ib.reset();
}

void Game::draw() {
    m_renderer->clear();

    m_shader->bind();
    m_texture->bind();
    m_shader->set_uniform_1i("u_texture", 0);
    
    m_view =
        glm::scale(glm::mat4(1.0f), glm::vec3(m_camera.zoom, m_camera.zoom, 1.0f)) *
        glm::translate(glm::mat4(1.0f), glm::vec3(-m_camera.x, -m_camera.y, 0));
    m_mvp = m_proj * m_view * m_model;

    {
        m_shader->set_uniform_mat4f("u_mvp", m_mvp);
        m_renderer->draw(*m_va, *m_ib, *m_shader);
    }
}