//
// Created by janek on 08.03.22.
//

#ifndef VIS_PROJECT_TRANSFERFNWIDGET_H
#define VIS_PROJECT_TRANSFERFNWIDGET_H

#include <QOpenGLWidget>
#include "../volume/TransferFunction.h"
#include "../volume/RendererIndex.h"
#include "../volume/UpdateDispatcher.h"
#include "../volume/SharedProperties.h"
#include "../oxidize.h"

class TransferFnWidget : public QOpenGLWidget, protected QOpenGLExtraFunctions{
    Q_OBJECT
public:
    TransferFnWidget(std::shared_ptr<UpdateDispatcher> dispatcher, std::shared_ptr<SharedProperties> properties, QWidget* parent = nullptr, Qt::WindowFlags f = Qt::WindowFlags{});

public slots:
    auto setTransferFunction(TransFnIndex transFn, Option<LinkToken> tFnLinkToken) -> void;
    auto update2() -> void;
    auto addSegment() -> void;
    auto sampleTransFn() -> void;

signals:
    auto addedSegment() -> void;
    auto segmentsEmpty() -> void;


private slots:
    auto colorSelected(const QColor& color) -> void;

protected:
    auto initializeGL() -> void override;
    auto resizeGL(i32 w, i32 h) -> void override;
    auto paintGL() -> void override;

    auto mousePressEvent(QMouseEvent* event) -> void override;
    auto mouseReleaseEvent(QMouseEvent* event) -> void override;
    auto mouseMoveEvent(QMouseEvent* event) -> void override;
    auto enterEvent(QEnterEvent* event) -> void override;
    auto leaveEvent(QEvent* event) -> void override;



private:
    TransferFunction* trans_fn;
    TransFnIndex trans_fn_index;
    Option<LinkToken> trans_fn_link_token;
    std::shared_ptr<UpdateDispatcher> dispatcher;
    std::shared_ptr<SharedProperties> properties;
};



#endif //VIS_PROJECT_TRANSFERFNWIDGET_H
