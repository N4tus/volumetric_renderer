//
// Created by janek on 08.03.22.
//

#include <QPainter>
#include <QColorDialog>
#include "TransferFnWidget.h"

TransferFnWidget::TransferFnWidget(QWidget* parent, Qt::WindowFlags f) : QOpenGLWidget{parent, f}, trans_fn{None} {

}

fn TransferFnWidget::setTransferFunction(MoveCell<TransferFunction> transFn) -> void {
    trans_fn = std::move(transFn.take());
    trans_fn->init();
}

fn TransferFnWidget::initializeGL() -> void {
    initializeOpenGLFunctions();
}

fn TransferFnWidget::resizeGL(i32 w, i32 h) -> void {
    if (trans_fn) {
        trans_fn->resize(w, h);
    }
}

fn TransferFnWidget::paintGL() -> void {
    if (trans_fn) {
        QPainter p{this};
        p.setRenderHint(QPainter::Antialiasing);
        p.setCompositionMode(QPainter::CompositionMode_Source);
        p.beginNativePainting();
        trans_fn->renderHistogram();
        p.endNativePainting();
        trans_fn->renderCurves(p);
    }
}

fn TransferFnWidget::update2() -> void{
    update();
}

fn TransferFnWidget::mousePressEvent(QMouseEvent* event) -> void {
    if (trans_fn) {
        let action { trans_fn->mousePress(event) };
        if (action == MousePressAction::Redraw) {
            update2();
        }
        if (action == MousePressAction::OpenColor) {
            let colorDialog{ new QColorDialog{QColor{0, 0, 0}}};
            connect(colorDialog, &QColorDialog::colorSelected, this, &TransferFnWidget::colorSelected);
            colorDialog->open();
        }
        if (action == MousePressAction::AddedSegment) {
            emit addedSegment();
        }
        if (action == MousePressAction::SegmentsEmpty) {
            emit segmentsEmpty();
        }
    }
}

fn TransferFnWidget::colorSelected(const QColor& color) -> void {
    if (trans_fn && trans_fn->colorSelected(color)) {
        update2();
    }
}

fn TransferFnWidget::mouseReleaseEvent(QMouseEvent* event) -> void {
    if (trans_fn) {
        if (trans_fn->mouseRelease(event)) {
            update2();
        }
    }
}

fn TransferFnWidget::mouseMoveEvent(QMouseEvent* event) -> void {
    if (trans_fn) {
        if (trans_fn->mouseMove(event)) {
            update2();
        }
    }
}

fn TransferFnWidget::addSegment() -> void {
    if (trans_fn) {
        trans_fn->addSegment();
    } else {
        emit addedSegment();
    }
}
