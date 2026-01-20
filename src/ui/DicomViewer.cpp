#include "ui/DicomViewer.h"
#include <QVBoxLayout>
#include <QFileDialog>
#include <QMessageBox>

#include "dcmtk/dcmjpeg/djdecode.h"

DicomViewer::DicomViewer(QWidget* parent)
    : QWidget(parent),
      window(0),
      level(0),
      dragging(false),
      overlayEnabled(true) {

    DJDecoderRegistration::registerCodecs();

    QVBoxLayout* layout = new QVBoxLayout(this);

    label = new ZoomLabel(this);
    scrollArea = new QScrollArea(this);
    scrollArea->setWidget(label);
    scrollArea->setAlignment(Qt::AlignCenter);
    scrollArea->setWidgetResizable(false);

    layout->addWidget(scrollArea);

    overlay = new DicomOverlayWidget(this);
    overlay->resize(size());
    overlay->show();

    setFocusPolicy(Qt::StrongFocus);
    setWindowTitle("Visualizador DICOM");
}

bool DicomViewer::openFile() {
    QString fileName = QFileDialog::getOpenFileName(
        this,
        "Selecione um arquivo DICOM",
        "",
        "DICOM Files (*.dcm);;All Files (*)"
    );

    if (fileName.isEmpty())
        return false;

    model = std::make_unique<DicomModel>();
    if (!model->load(fileName.toStdString())) {
        QMessageBox::critical(this, "Erro", "Não foi possível abrir o arquivo DICOM.");
        return false;
    }

    window = model->image().isNull() ? 0 : 1;
    level  = window;

    label->setImage(model->image());
    overlay->setText(model->overlayText());

    return true;
}

void DicomViewer::keyPressEvent(QKeyEvent* event) {
    if (event->key() == Qt::Key_P) {
        overlayEnabled = !overlayEnabled;
        overlay->setVisibleOverlay(overlayEnabled);
    }
}

void DicomViewer::mousePressEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton && model && model->isValid()) {
        dragging = true;
        lastPos = event->pos();
    }
}

void DicomViewer::mouseMoveEvent(QMouseEvent* event) {
    if (dragging && model && model->isValid()) {
        QPoint delta = event->pos() - lastPos;
        lastPos = event->pos();

        double w = model->window();
        double l = model->level();

        w += delta.x() * 4.0;
        l -= delta.y() * 4.0;

        model->adjustWindowLevel(w, l);

        label->setImage(model->image());
    }
}

void DicomViewer::mouseReleaseEvent(QMouseEvent*) {
    dragging = false;
}

void DicomViewer::resizeEvent(QResizeEvent* event) {
    QWidget::resizeEvent(event);
    overlay->resize(event->size());
}
