//
// Created by janek on 16.04.22.
//

// You may need to build the project (run Qt uic code generator) to get "ui_MainHeaderBar.h" resolved
#include <QMimeData>
#include <QDrag>

#include "FlowLayout.h"
#include "MainHeaderBar.h"
#include "ui_MainHeaderBar.h"

MainHeaderBar::MainHeaderBar(std::shared_ptr<UpdateDispatcher> dispatcher, std::shared_ptr<ColorStore> colorStore, std::span<LinkToken> tokens, QWidget* parent) :
        QWidget{parent}, ui{new Ui::MainHeaderBar}, dispatcher{std::move(dispatcher)} {
    ui->setupUi(this);
    connect(ui->load_data, &QToolButton::released, this, &MainHeaderBar::loadData);

    for (let token : tokens) {
        auto linkTokenWidget{ new LinkTokenWidget{colorStore, token} };
        connect(linkTokenWidget, &LinkTokenWidget::dragStart, this, &MainHeaderBar::dragStart);
        ui->token_layout->insertWidget(ui->token_layout->count()-2, linkTokenWidget);
    }

#ifdef QT_DEBUG
    let line{ new QFrame{} };
    line->setObjectName(QString::fromUtf8("line"));
    line->setFrameShape(QFrame::VLine);
    line->setFrameShadow(QFrame::Sunken);
    line->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Maximum);
    line->setMinimumHeight(29);
    let reloadShaderButton{ new QToolButton{} };
    reloadShaderButton->setText(QString{"🔄"});
    reloadShaderButton->setContentsMargins(0, 1, 0, 1);
    auto f{ reloadShaderButton->font() };
    f.setPixelSize(16);
    reloadShaderButton->setFont(f);

    ui->layout->insertWidget(1, line);
    ui->layout->insertWidget(2, reloadShaderButton);
    connect(reloadShaderButton, &QToolButton::released, this, &MainHeaderBar::reloadShader);
#endif
}

MainHeaderBar::~MainHeaderBar() {
    delete ui;
}

fn MainHeaderBar::dragStart(LinkTokenWidget* origin) -> void {
    QByteArray linkTokenWidgetData{};
    QDataStream dataStream{&linkTokenWidgetData, QIODevice::WriteOnly};
    dataStream << origin->serdeRepresentation();

    let mime{ new QMimeData{} };
    mime->setData("application/x-linkTokenWidgetData", linkTokenWidgetData);

    let drag{ new QDrag{this} };
    drag->setMimeData(mime);
    drag->setPixmap(origin->pixmap());

    drag->exec(Qt::CopyAction, Qt::CopyAction);
}
