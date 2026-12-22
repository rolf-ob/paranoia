#pragma once

#include <memory>
#include <optional>

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"

#include "../game/game_state.h"
#include "../game/actions.h"
#include "../game/action_handler.h"

#include "camera.h"
#include "constants.h"

#include "../graphics/texture.h"

class Renderer;
class Shader;
class Texture;
class VertexArray;
class VertexBuffer;
class IndexBuffer;

struct GLFWwindow;

class GameClient
{
public:
    GameClient();
    ~GameClient();
    void run();

private:
    enum TextureIds {
        TILE,
        TILE_DARK,
        TILE_HOVERED,
        TILE_DARK_HOVERED,
        TILE_SELECTED,
        TILE_DARK_SELECTED,
        PLAYER
    };

    static void framebuffer_size_callback(GLFWwindow* window, int width, int height);
    void resize(int width, int height);

    static void scroll_callback(GLFWwindow* window, double x_offset, double y_offset);
    void on_scroll(double yoffset);
    void zoom_at(float px, float py, float notches);
    static void mouse_button_callback(GLFWwindow* window, int button, int action, int mods);
    void on_mouse(int button, int action, int mods);

    void init_drawing();
    void cleanup_drawing();

    glm::vec2 get_mouse_world_position();
    unsigned int get_texture_slot(const Texture* texture);
    void add_textured_quad(glm::vec2 center, glm::vec2 size, const Texture* texture);
    bool is_tile_visible(glm::vec2 center, float view_left, float view_right, float view_bottom, float view_top);
    void flush();

    void handle_input();
    void update();
    void draw();

    GameState m_state;
    ActionHandler m_action_handler;
    GLFWwindow* m_window = nullptr;
    int m_w_width  = consts::WIDTH;
    int m_w_height = consts::HEIGHT;
    int m_fb_width;
    int m_fb_height;

    Camera m_camera;
    float m_delta_time_seconds = 0.0f;
    double m_last_frame = 0.0;

    std::vector<const Texture*> m_batch_textures;
    std::optional<HexCoord> m_hovered_tile;
    std::optional<HexCoord> m_selected_tile;

    std::unique_ptr<Renderer> m_renderer;
    std::unique_ptr<Shader> m_shader;

    std::array<std::unique_ptr<Texture>, consts::MAX_TEXTURE_SLOTS> m_textures;

    std::vector<float> m_vertices;
    std::vector<unsigned int> m_indices;
    unsigned int m_vertex_count = 0;

    std::unique_ptr<VertexArray> m_va;
    std::unique_ptr<VertexBuffer> m_vb;
    std::unique_ptr<IndexBuffer> m_ib;

    glm::mat4 m_proj;
    glm::mat4 m_view;
    glm::mat4 m_model;
    glm::mat4 m_mvp;
};