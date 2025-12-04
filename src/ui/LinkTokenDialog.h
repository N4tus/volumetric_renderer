//
// Created by janek on 10.05.22.
//

#ifndef VIS_PROJECT_LINKTOKENDIALOG_H
#define VIS_PROJECT_LINKTOKENDIALOG_H


#include <QDialog>
#include <QPushButton>
#include <QColorDialog>
#include <QComboBox>
#include "../volume/property_link.h"
#include "../oxidize.h"

#define auto auto
class SelectColorButton : public QPushButton {
    Q_OBJECT
public:
    SelectColorButton(QWidget* parent);

    auto getColor() const -> const QColor&;

public slots:
    auto setColor(QColor c) -> void;
    auto updateColor() -> void;
    auto changeColor() -> void;

private:
    QColor color;
};

class LinkTokenDialog : public QDialog{
    Q_OBJECT
public:
    explicit LinkTokenDialog(QColor startColor, QWidget* parent = nullptr, Qt::WindowFlags f = Qt::WindowFlags{});

    auto getData() -> Option<std::pair<PropertyLinkType, QColor>>;

private:
    SelectColorButton* color_btn;
    QComboBox* property_box;
};



#endif //VIS_PROJECT_LINKTOKENDIALOG_H
