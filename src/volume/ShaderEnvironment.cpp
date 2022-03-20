//
// Created by janek on 08.03.22.
//

#include "ShaderEnvironment.h"

ShaderEnvironment::ShaderEnvironment() : QObject{nullptr}, initialized{false}{

}

fn createShader(QOpenGLShaderProgram& program, const QString& name, const QString& vertex, const QString& fragment) {
    QString file{};
    file.push_back("shader:");
    file.push_back(vertex);
    file.push_back("-vs.glsl");
    if (!program.addShaderFromSourceFile(QOpenGLShader::Vertex, file)) {
        qDebug() << "Could not load" << vertex << "vertex shader for" << name << "!";
    }
    file.clear();
    file.push_back("shader:");
    file.push_back(fragment);
    file.push_back("-fs.glsl");
    if (!program.addShaderFromSourceFile(QOpenGLShader::Fragment, file)) {
        qDebug() << "Could not load" << fragment << "fragment shader for" << name << "!";
    }

    if (!program.link()) {
        qDebug() << "Could not link" << name << "shader!";
    }
}

fn createCompute(QOpenGLShaderProgram& program, const QString& name, const QString& compute) {
    QString file{};
    file.push_back("shader:");
    file.push_back(compute);
    file.push_back("-cs.glsl");
    if (!program.addShaderFromSourceFile(QOpenGLShader::Compute, file)) {
        qDebug() << "Could not load" << name << "compute shader for" << name << "!";
    }
    if (!program.link()) {
        qDebug() << "Could not link" << name << "compute shader!";
    }
}

fn ShaderEnvironment::init() -> void {
    if (!initialized) {
        initializeOpenGLFunctions();
        createShader(xray_average, "xray average", "volume", "xray_average");
        createShader(xray_maximum, "xray maximum", "volume", "xray_maximum");
        createShader(cube, "cube", "cube", "cube");
        createShader(depth_texture, "depth_texture", "depth_texture_quad", "depth_texture_quad");
        createShader(histogram, "histogram", "depth_texture_quad", "histogram_quad");
        createCompute(histogram_gradient, "histogram gradient", "histogram_gradient");
        createCompute(histogram_postprocess, "histogram postprocess", "histogram_postprocess");
        initialized = true;
    }
}

#ifdef QT_DEBUG
fn ShaderEnvironment::reload() -> void {
    xray_average.removeAllShaders();
    xray_average.release();
    xray_maximum.removeAllShaders();
    xray_maximum.release();
    cube.removeAllShaders();
    cube.release();
    depth_texture.removeAllShaders();
    depth_texture.release();
    histogram.removeAllShaders();
    histogram.release();
    histogram_gradient.removeAllShaders();
    histogram_gradient.release();
    histogram_postprocess.removeAllShaders();
    histogram_postprocess.release();
    createShader(xray_average, "xray average", "volume", "xray_average");
    createShader(xray_maximum, "xray maximum", "volume", "xray_maximum");
    createShader(cube, "cube", "cube", "cube");
    createShader(depth_texture, "depth_texture", "depth_texture_quad", "depth_texture_quad");
    createShader(histogram, "histogram", "depth_texture_quad", "histogram_quad");
    createCompute(histogram_gradient, "histogram gradient", "histogram_gradient");
    createCompute(histogram_postprocess, "histogram postprocess", "histogram_postprocess");
}
#endif