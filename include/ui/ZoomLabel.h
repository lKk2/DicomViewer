#pragma once
#include <QLabel>
#include <QImage>
#include <QWheelEvent>
#include <QPixmap>
#include <algorithm>

class ZoomLabel : public QLabel {
    Q_OBJECT
public:
    explicit ZoomLabel(QWidget* parent = nullptr);

    void setImage(const QImage& image);

protected:
    void wheelEvent(QWheelEvent* event) override;

private:
    void updateDisplay();

    QImage original;
    double scaleFactor = 1.0;
};
