#include "ui/DicomViewer.h"
#include <QApplication>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    DicomViewer viewer;
    if (!viewer.openFile())
        return 0;

    viewer.showMaximized();
    return app.exec();
}
