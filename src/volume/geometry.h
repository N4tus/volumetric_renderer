//
// Created by janek on 04.02.22.
//

#ifndef VIS_PROJECT_GEOMETRY_H
#define VIS_PROJECT_GEOMETRY_H

#include <QOpenGLBuffer>
#include <QVector3D>
#include <QDebug>

#include "../oxidize.h"

extern constinit QVector3D QUAD_VERTEX_DATA[4];
extern constinit u16 QUAD_INDEX_DATA[6];
extern constinit QVector3D CUBE_VERTEX_DATA[8];
extern constinit u16 CUBE_INDEX_DATA[36];

class GeometryBuffer {
public:
    NO_COPY(GeometryBuffer);

    template<usize V, usize I>
    GeometryBuffer(QVector3D (&vert)[V], u16 (&indi)[I]) :
            vertex_buffer{new QOpenGLBuffer{QOpenGLBuffer::VertexBuffer}},
            index_buffer{new QOpenGLBuffer{QOpenGLBuffer::IndexBuffer}},
            vertices{vert},
            indices{indi},
            vertices_count{V},
            indices_count{I}
    {
        qDebug() << "vertex count:" << V << "index count:" << I;
    }

    GeometryBuffer(GeometryBuffer&& buffer) noexcept;
    GeometryBuffer& operator=(GeometryBuffer&& buffer) noexcept;
    ~GeometryBuffer();

    fn bind() const -> void;
    fn unbind() const -> void;
    fn draw() const -> void;
    fn create() const -> void;

private:
    // static
    QVector3D* vertices;
    u16* indices;

    // allocated
    QOpenGLBuffer* vertex_buffer;
    QOpenGLBuffer* index_buffer;

    //normal
    usize vertices_count;
    usize indices_count;
};

#endif //VIS_PROJECT_GEOMETRY_H
