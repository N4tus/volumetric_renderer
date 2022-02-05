//
// Created by janek on 04.02.22.
//

#include "geometry.h"

constinit QVector3D QUAD_VERTEX_DATA[4] {
        QVector3D{-1.0f, -1.0f,  0.0f}, // bottom left corner
        QVector3D{-1.0f,  1.0f,  0.0f}, // top left corner
        QVector3D{ 1.0f,  1.0f,  0.0f}, // top right corner
        QVector3D{ 1.0f, -1.0f,  0.0f}  // bottom right corner
};

constinit u16 QUAD_INDEX_DATA[6] {
        0, 1, 2, // first triangle (bottom left - top left - top right)
        0, 2, 3, // second triangle (bottom left - top right - bottom right)
};

constinit QVector3D CUBE_VERTEX_DATA[8] {
        // front
        QVector3D{-1.0f, -1.0f,  1.0f},
        QVector3D{ 1.0f, -1.0f,  1.0f},
        QVector3D{ 1.0f,  1.0f,  1.0f},
        QVector3D{-1.0f,  1.0f,  1.0f},

        // back
        QVector3D{-1.0f, -1.0f, -1.0f},
        QVector3D{ 1.0f, -1.0f, -1.0f},
        QVector3D{ 1.0f,  1.0f, -1.0f},
        QVector3D{-1.0f,  1.0f, -1.0f},
};

constinit u16 CUBE_INDEX_DATA[36] {
        // front
        0, 1, 2,
        2, 3, 0,
        // right
        1, 5, 6,
        6, 2, 1,
        // back
        7, 6, 5,
        5, 4, 7,
        // left
        4, 0, 3,
        3, 7, 4,
        // bottom
        4, 5, 1,
        1, 0, 4,
        // top
        3, 2, 6,
        6, 7, 3
};

GeometryBuffer::GeometryBuffer(GeometryBuffer&& buffer) noexcept :
    index_buffer{buffer.index_buffer},
    vertex_buffer{buffer.vertex_buffer},
    vertices{buffer.vertices},
    indices{buffer.indices},
    vertices_count{buffer.vertices_count},
    indices_count{buffer.indices_count}
{
    buffer.index_buffer = nullptr;
    buffer.vertex_buffer = nullptr;
}

GeometryBuffer& GeometryBuffer::operator=(GeometryBuffer &&buffer) noexcept {
    index_buffer = buffer.index_buffer;
    vertex_buffer = buffer.vertex_buffer;
    buffer.index_buffer = nullptr;
    buffer.vertex_buffer = nullptr;
    vertices = buffer.vertices;
    indices = buffer.indices;
    vertices_count = buffer.vertices_count;
    indices_count = buffer.indices_count;
    return *this;
}

GeometryBuffer::~GeometryBuffer() {
    delete index_buffer;
    delete vertex_buffer;
}

fn GeometryBuffer::bind() const -> void {
    this->vertex_buffer->bind();
    this->index_buffer->bind();
}

fn GeometryBuffer::unbind() -> void {
    this->vertex_buffer->release();
    this->index_buffer->release();
}

fn GeometryBuffer::draw() const -> void {
    glDrawElements(GL_TRIANGLES, static_cast<i32>(indices_count), GL_UNSIGNED_SHORT, nullptr);
}

fn GeometryBuffer::create() -> void {
    this->index_buffer->create();
    this->index_buffer->bind();
    this->index_buffer->allocate(this->indices, static_cast<i32>(this->indices_count * sizeof(u16)));

    this->vertex_buffer->create();
    this->vertex_buffer->bind();
    this->vertex_buffer->allocate(this->vertices, static_cast<i32>(this->vertices_count * sizeof(QVector3D)));
}
