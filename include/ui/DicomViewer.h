#pragma once
#include <QWidget>
#include <QScrollArea>
#include <QMouseEvent>
#include <memory>

#include "ui/ZoomLabel.h"
#include "ui/DicomOverlayWidget.h"
#include "model/DicomModel.h"

class DicomViewer : public QWidget {
    Q_OBJECT
public:
    explicit DicomViewer(QWidget* parent = nullptr);

    bool openFile();

protected:
    void keyPressEvent(QKeyEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;

private:
    std::unique_ptr<DicomModel> model;

    ZoomLabel* label;
    QScrollArea* scrollArea;
    DicomOverlayWidget* overlay;

    double window;
    double level;
    bool dragging;
    bool overlayEnabled;
    QPoint lastPos;

    QStringList buildOverlayText();
};
