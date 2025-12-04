//
// Created by janek on 12.02.22.
//

#ifndef VIS_PROJECT_INSTANCESPLITTER_H
#define VIS_PROJECT_INSTANCESPLITTER_H

#include <QWidget>
#include <QSplitter>
#include "../oxidize.h"

class InstanceSplitter;

class InstanceElement : public QWidget {
    Q_OBJECT
public:
    explicit InstanceElement(QWidget* parent = nullptr);

signals:
    auto removeWidget(InstanceElement* self) -> void;

public slots:
    auto remove() -> void;

protected:
    virtual auto instantiate() -> void = 0;
    auto indexInSplitter() -> u32;

private:
    auto instantiateView(InstanceSplitter* mvs) -> void;
    auto init(Qt::Orientation orientation) -> void;

private:
    Qt::Orientation orientation;
    u32 index_in_splitter;
    bool instantiated;

    friend class InstanceSplitter;
};

class InstanceSplitter : public QSplitter {
Q_OBJECT

struct Creators {
    InstanceElement* left;
    InstanceElement* right;

    inline auto deleteLater() const -> void {
        left->deleteLater();
        right->deleteLater();
    }
};

public:
    struct Param {
        QWidget* parent = nullptr;
        Qt::Orientation orientation = Qt::Orientation::Vertical;
        usize maximum = std::numeric_limits<usize>::max();
    };

    explicit InstanceSplitter(Param param);

signals:
    auto contentEmpty() -> void;
    auto contentFull() -> void;
    auto contentPartial() -> void;

public slots:
    auto removeWidget(InstanceElement* widget) -> void;

protected:
    virtual auto newElement() -> InstanceElement* = 0;
    auto instantiateElement(InstanceElement* element) -> void;

private slots:
    auto handleSplitterMoved(i32 pos, i32 index) -> void;
    auto init() -> void;

private:
    auto newElementInit() -> InstanceElement*;
    auto updateElementIndices() -> void;

private:
    usize maximum;
    usize instantiated_elements;
    Option<Creators> creators;
    bool last_content_signal_was_partial;

    friend class InstanceElement;
};


#endif //VIS_PROJECT_INSTANCESPLITTER_H
