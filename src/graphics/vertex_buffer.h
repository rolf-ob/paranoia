#pragma once

class VertexBuffer{
private:
    unsigned int m_renderer_id;
    unsigned int m_capacity;

public:
    VertexBuffer(unsigned int capacity);
    ~VertexBuffer();

    void bind() const;
    void unbind() const;
    void update(const void* data, unsigned int size);
};