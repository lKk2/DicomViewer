#include "ui/ZoomLabel.h"

ZoomLabel::ZoomLabel(QWidget* parent)
    : QLabel(parent), scaleFactor(1.0) {}

void ZoomLabel::setImage(const QImage& image) {
    original = image;
    updateDisplay();
}

void ZoomLabel::wheelEvent(QWheelEvent* event) {
    scaleFactor *= (event->angleDelta().y() > 0) ? 1.1 : 0.9;
    scaleFactor = std::clamp(scaleFactor, 0.1, 5.0);
    updateDisplay();
}

void ZoomLabel::updateDisplay() {
    if (original.isNull()) return;
    setPixmap(QPixmap::fromImage(original).scaled(original.size() * scaleFactor,
        Qt::KeepAspectRatio, Qt::SmoothTransformation));
    adjustSize();
}
