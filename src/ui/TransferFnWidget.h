//
// Created by janek on 08.03.22.
//

#ifndef VIS_PROJECT_TRANSFERFNWIDGET_H
#define VIS_PROJECT_TRANSFERFNWIDGET_H

#include <QOpenGLWidget>
#include "../volume/TransferFunction.h"
#include "../util/MoveCell.h"
#include "../oxidize.h"

class TransferFnWidget : public QOpenGLWidget, protected QOpenGLExtraFunctions{
    Q_OBJECT
public:
    explicit TransferFnWidget(QWidget* parent = nullptr, Qt::WindowFlags f = Qt::WindowFlags{});

public slots:
    fn setTransferFunction(MoveCell<TransferFunction> transFn) -> void;
    fn update2() -> void;
    fn addSegment() -> void;

signals:
    fn addedSegment() -> void;
    fn segmentsEmpty() -> void;

private slots:
    fn colorSelected(const QColor& color) -> void;

protected:
    fn initializeGL() -> void override;
    fn resizeGL(i32 w, i32 h) -> void override;
    fn paintGL() -> void override;

    fn mousePressEvent(QMouseEvent* event) -> void override;
    fn mouseReleaseEvent(QMouseEvent* event) -> void override;
    fn mouseMoveEvent(QMouseEvent* event) -> void override;


private:
    Option<TransferFunction> trans_fn;
};


#endif //VIS_PROJECT_TRANSFERFNWIDGET_H
