#pragma once

#include <memory>

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"

#include "camera.h"

class Renderer;
class Shader;
class Texture;
class VertexArray;
class VertexBuffer;
class IndexBuffer;

struct GLFWwindow;

class Game {
public:
    Game();
    ~Game();
    void run();

private:
    static void framebuffer_size_callback(GLFWwindow* window, int width, int height);
    void resize(int width, int height);

    static void scroll_callback(GLFWwindow* window, double x_offset, double y_offset);
    void on_scroll(double yoffset);
    void zoom_at(float px, float py, float notches);

    void init_drawing();
    void cleanup_drawing();

    void handle_input();
    void update();
    void draw();

    std::unique_ptr<Renderer> m_renderer;
    std::unique_ptr<Shader> m_shader;

    std::unique_ptr<Texture> m_texture0;
    std::unique_ptr<Texture> m_texture1;
    std::unique_ptr<Texture> m_texture2;
    std::unique_ptr<Texture> m_texture3;
    std::unique_ptr<Texture> m_texture4;
    std::unique_ptr<Texture> m_texture5;
    std::unique_ptr<Texture> m_texture6;
    std::unique_ptr<Texture> m_texture7;
    std::unique_ptr<Texture> m_texture8;
    std::unique_ptr<Texture> m_texture9;
    std::unique_ptr<Texture> m_texture10;
    std::unique_ptr<Texture> m_texture11;
    std::unique_ptr<Texture> m_texture12;
    std::unique_ptr<Texture> m_texture13;
    std::unique_ptr<Texture> m_texture14;
    std::unique_ptr<Texture> m_texture15;

    std::unique_ptr<VertexArray> m_va;
    std::unique_ptr<VertexBuffer> m_vb;
    std::unique_ptr<IndexBuffer> m_ib;

    glm::mat4 m_proj;
    glm::mat4 m_view;
    glm::mat4 m_model;
    glm::mat4 m_mvp;
    Camera m_camera;
    
    GLFWwindow* m_window = nullptr;
};