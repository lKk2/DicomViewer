#pragma once
#include <QWidget>
#include <QStringList>

class DicomOverlayWidget : public QWidget {
    Q_OBJECT
public:
    explicit DicomOverlayWidget(QWidget* parent = nullptr);

    void setText(const QStringList& lines);
    void setVisibleOverlay(bool visible);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    QStringList textLines;
    bool overlayVisible;
};
