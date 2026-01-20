#include "ui/DicomOverlayWidget.h"
#include <QPainter>

DicomOverlayWidget::DicomOverlayWidget(QWidget* parent)
    : QWidget(parent), overlayVisible(true) {
    setAttribute(Qt::WA_TransparentForMouseEvents);
    setAttribute(Qt::WA_NoSystemBackground);
    setAttribute(Qt::WA_AlwaysStackOnTop);
}

void DicomOverlayWidget::setText(const QStringList& lines) {
    textLines = lines;
    update();
}

void DicomOverlayWidget::setVisibleOverlay(bool visible) {
    overlayVisible = visible;
    update();
}

void DicomOverlayWidget::paintEvent(QPaintEvent*) {
    if (!overlayVisible || textLines.isEmpty()) return;

    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    QFont font("Consolas", 10);
    p.setFont(font);
    QFontMetrics fm(font);

    int margin = 10;
    int lineHeight = fm.height();
    int width = 350;
    int height = lineHeight * textLines.size() + margin * 2;

    QRect bgRect(margin, margin, width, height);
    p.setBrush(QColor(0, 0, 0, 150));
    p.setPen(Qt::NoPen);
    p.drawRoundedRect(bgRect, 6, 6);

    p.setPen(Qt::white);
    int y = margin + lineHeight;
    for (const QString& line : textLines) {
        p.drawText(margin + 10, y, line);
        y += lineHeight;
    }
}
