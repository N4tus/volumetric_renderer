//
// Created by janek on 08.03.22.
//

#include <range/v3/view/iota.hpp>
#include <QPainter>
#include <QMenu>
#include "TransferFunction.h"

static constexpr i32 RADIUS{ 5 };

TransferFunction::TransferFunction(std::shared_ptr<VolumeTexture> volTex, std::shared_ptr<GeometryEnvironment> geoEnv, std::shared_ptr<ShaderEnvironment> shaderEnv, i32 width, i32 height) :
    segments{},
    vol_tex{std::move(volTex)},
    shader{std::move(shaderEnv)},
    geo_env{std::move(geoEnv)},
    initialized{false},
    segment_to_add{true},
    width{static_cast<f32>(width)},
    height{static_cast<f32>(height)},
    selected_point{},
    selected_point_for_color{},
    last_selected_segment{},
    last_mouse_pos{}
{ }

fn TransferFunction::renderHistogram() -> void {
    glClearColor(1.0f,1.0f,1.0f,1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    shader->histogram.bind();

    glActiveTexture(GL_TEXTURE0);
    vol_tex->bindHistogram();
    shader->histogram.setUniformValue("histogram", 0);

    let red{ QColor{255, 0, 0} };
    shader->histogram.setUniformValue("color", red);

    geo_env->quad.bind();

    let location{ shader->histogram.attributeLocation("vertexPosition") };
    shader->histogram.enableAttributeArray(location);
    shader->histogram.setAttributeBuffer(location,GL_FLOAT,0,3,sizeof(QVector3D));

    geo_env->quad.draw();

    geo_env->quad.unbind();
    vol_tex->unbindHistogram();
    shader->histogram.release();
}

fn TransferFunction::init() -> void {
    if (!initialized) {
        initializeOpenGLFunctions();
        initialized = true;
    }
    segments.clear();
    segment_to_add = true;
    selected_point = None;
    selected_point_for_color = None;
    last_selected_segment = None;
    last_mouse_pos = QPoint{};
}

fn TransferFunction::renderCurves(QPainter& p) -> void {
    for (let& seg : segments) {
        p.setBrush({seg.color});
        p.setPen({seg.color});
        Option<std::pair<i32, i32>> previous{ None };
        for(let vec : seg.points) {
            let x{ static_cast<i32>(vec.x*width) };
            let y{ static_cast<i32>(vec.y*height) };
            p.drawEllipse(x-RADIUS, y-RADIUS, RADIUS*2, RADIUS*2);
            if (previous) {
                p.drawLine(previous->first, previous->second, x, y);
            }
            previous = std::make_pair(x, y);
        }
    }
}

fn TransferFunction::mouseMove(QMouseEvent* event) -> bool {
    let p{ event->pos() };
    defer(last_mouse_pos = p);
    if (selected_point) {
        auto& seg{ segments[selected_point->segment] };
        if (event->modifiers() & Qt::ControlModifier) {
            for (auto& point : seg.points) {
                point.x = std::clamp(point.x - static_cast<f32>(last_mouse_pos.x()-p.x()) / width, 0.0f, 1.0f);
                point.y = std::clamp(point.y - static_cast<f32>(last_mouse_pos.y()-p.y()) / height, 0.0f, 1.0f);
            }
        } else {
            seg.points[selected_point->point].x = std::clamp(static_cast<f32>(p.x()) / width, 0.0f, 1.0f);
            seg.points[selected_point->point].y = std::clamp(static_cast<f32>(p.y()) / height, 0.0f, 1.0f);

            sortAndCorrect();
        }
        return true;
    } else {
        return false;
    }
}

fn TransferFunction::mousePress(QMouseEvent* event) -> MousePressAction {
    let p{ event->pos() };
    last_mouse_pos = p;
    let x{ static_cast<f32>(p.x()) / width };
    let y{ static_cast<f32>(p.y()) / height };
    selected_point_for_color = None;
    if (event->button() == Qt::RightButton) {
        selected_point = None;
        if (let pIdx{ checkPointCollision(QVector2D{p}) }; pIdx) {
            QMenu contextMenu{};
            contextMenu.addAction("change color");
            contextMenu.addAction("remove");
            contextMenu.addAction("remove segment");

            if (let action{ contextMenu.exec(event->globalPosition().toPoint()) }; action) {
                qDebug() << "test" << action->text();
                if (action->text() == "change color") {
                    selected_point_for_color = pIdx;
                    last_selected_segment = pIdx;
                    return MousePressAction::OpenColor;
                } else if (action->text() == "remove") {
                    auto& seg{ segments[pIdx->segment] };
                    seg.points.erase(seg.points.begin() + pIdx->point);
                    last_selected_segment = pIdx;
                    u8 actions{ MousePressAction::Redraw };
                    if (seg.points.empty() && removeSegment(*pIdx)) {
                        actions |= MousePressAction::SegmentsEmpty;
                    }
                    return actions;
                } else if (action->text() == "remove segment") {
                    u8 actions{ MousePressAction::Redraw };
                    if (removeSegment(*pIdx)) {
                        actions |= MousePressAction::SegmentsEmpty;
                    }
                    return actions;
                }
            }
        }
        return MousePressAction::NoAction;
    } else {
        if (segment_to_add) {
            selected_point_for_color = PointIdx{ static_cast<u8>(segments.size()), 0 };
            last_selected_segment = selected_point_for_color;
            segments.emplace_back();
            auto last{ --segments.end() };
            last->points.push_back({
                x,
                y,
                static_cast<u8>(0)
            });
            segment_to_add = false;
            return MousePressAction::Redraw | MousePressAction::OpenColor | MousePressAction::AddedSegment;
        } else {
            if (let pIdx{ checkPointCollision(QVector2D{p}) }; pIdx) {
                selected_point = pIdx;
                last_selected_segment = pIdx;
            } else {
                let segmentIdx{ last_selected_segment ? last_selected_segment->segment : static_cast<u8>(segments.size()-1) };

                auto last{ segments.begin() + segmentIdx };
                selected_point = PointIdx{segmentIdx, static_cast<u8>(last->points.size())};
                last->points.push_back({
                    x,
                    y,
                    static_cast<u8>(last->points.size())
                });
                sortAndCorrect();
            }
            return MousePressAction::Redraw;
        }
    }
}

fn TransferFunction::mouseRelease(QMouseEvent* event) -> bool {
    selected_point = None;
    return false;
}

fn TransferFunction::checkPointCollision(QVector2D mp) -> Option<PointIdx> {
    u8 segmentIdx{ 0 };
    for (let& seg : segments) {
        u8 pointIdx{ 0 };
        for(let vec : seg.points) {
            let x{ vec.x * width };
            let y{ vec.y * height };
            if (QVector2D{x, y}.distanceToPoint(mp) <= RADIUS) {
                return PointIdx{segmentIdx, pointIdx};
            }
            pointIdx++;
        }
        segmentIdx++;
    }
    return None;
}

fn TransferFunction::colorSelected(const QColor& color) -> bool {
    if (selected_point_for_color) {
        segments[selected_point_for_color->segment].color = color;
        return true;
    } else {
        return false;
    }
}

fn TransferFunction::addSegment() -> void {
    segment_to_add = true;
}

fn TransferFunction::sortAndCorrect() -> void {
    if (selected_point) {
        auto& seg{ segments[selected_point->segment] };
        for (int i{0}; i < seg.points.size(); ++i) {
            seg.points[i].idx = i;
        }
        std::sort(seg.points.begin(), seg.points.end(), [](const IndexedPoint& left, const IndexedPoint& right){
            return left.x <= right.x;
        });
        for (int i{0}; i < seg.points.size(); ++i) {
            if (seg.points[i].idx == selected_point->point) {
                selected_point->point = i;
                break;
            }
        }
    }
}

fn TransferFunction::removeSegment(PointIdx pIdx) -> bool {
    segments.erase(segments.begin() + pIdx.segment);
    selected_point = None;
    selected_point_for_color = None;
    last_selected_segment = None;
    if (segments.empty()) {
        segment_to_add = true;
        return true;
    } else {
        return false;
    }
}

fn TransferFunction::resize(i32 w, i32 h) -> void {
    width = static_cast<f32>(w);
    height = static_cast<f32>(h);
}


fn TransferFunction::writeToTex(GLTex& tex) -> void {
    tex.setBorderColor(0.0f, 0.0f, 0.0f, 0.0f);
    tex.setWrapMode(QOpenGLTexture::ClampToBorder);
    tex.setFormat(QOpenGLTexture::RGBA32F);
    tex.setMinificationFilter(QOpenGLTexture::Linear);
    tex.setMagnificationFilter(QOpenGLTexture::Linear);
    tex.setAutoMipMapGenerationEnabled(false);
    tex.setSize(TRANS_FN_TEX_SIZE);
    tex.allocateStorage();

    std::array<std::array<f32, 4>, TRANS_FN_TEX_SIZE> transFnData{};
    sample(transFnData);

    tex.setData(QOpenGLTexture::RGBA, QOpenGLTexture::Float32, transFnData.data());
}

fn TransferFunction::sample(std::array<std::array<f32, 4>, TRANS_FN_TEX_SIZE>& buffer) -> void {
    std::vector<std::array<f32, TRANS_FN_TEX_SIZE>> segmentAlphaPoints{};
    segmentAlphaPoints.resize(segments.size());

    let toIdx{ [](f32 x, bool lowerBound){ return static_cast<i32>(std::ceil(x * TRANS_FN_TEX_SIZE)); } };

    for (let segIdx : ranges::views::ints(0, static_cast<i32>(segments.size()))) {
        let& seg{ segments[segIdx].points };
        let& col{ segments[segIdx].color };
        auto& sap{ segmentAlphaPoints[segIdx] };
        if (seg.size() >= 2) {
            auto lower{ seg.front().x };
            auto lowerIdx{ 0 };
            for (let i : ranges::views::ints(toIdx(lower, true), toIdx(seg.back().x, false))) {
                let x{ static_cast<f32>(i)/TRANS_FN_TEX_SIZE_F };
                auto upperIdx{ lowerIdx+1 };
                auto upper{ seg[upperIdx].x };
                while (x > upper && upperIdx < seg.size()-1) {
                    lowerIdx++;
                    upperIdx++;
                    lower = seg[lowerIdx].x;
                    upper = seg[upperIdx].x;
                }
                sap[i] = std::lerp(seg[lowerIdx].y, seg[upperIdx].y, (x-lower)/(upper - lower));
            }
        }
    }
    for (let i : ranges::views::ints(0, TRANS_FN_TEX_SIZE)) {
        f32 r{0.0}, g{0.0}, b{0.0};
        f32 alpha{0.0};
        f32 alphaSum{0.0};
        for (let segIdx : ranges::views::ints(0, static_cast<i32>(segments.size()))) {
            let sapValue{ segmentAlphaPoints[segIdx][i] };
            alpha = std::max(alpha, sapValue);
            alphaSum += sapValue;
        }
        if (alphaSum != 0.0) {
            for (let segIdx : ranges::views::ints(0, static_cast<i32>(segments.size()))) {
                let sapValue{ segmentAlphaPoints[segIdx][i] };
                f32 sr{0.0}, sg{0.0}, sb{0.0};
                segments[segIdx].color.getRgbF(&sr, &sg, &sb);
                r += sr * (sapValue / alphaSum);
                g += sg * (sapValue / alphaSum);
                b += sb * (sapValue / alphaSum);
            }
        }
        buffer[i] = {r, g, b, alpha};
    }
}
