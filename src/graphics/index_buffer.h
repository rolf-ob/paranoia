#pragma once

class IndexBuffer{
private:
    unsigned int m_renderer_id;
    unsigned int m_count;
    unsigned int m_capacity;

public:
    IndexBuffer(unsigned int capacity);
    ~IndexBuffer();

    void bind() const;
    void unbind() const;
    void update(const unsigned int* data, unsigned int count);

    inline unsigned int get_count() const {return m_count;}
};