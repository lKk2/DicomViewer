#pragma once

#include <dcmtk/dcmdata/dctk.h>
#include <dcmtk/dcmimgle/dcmimage.h>
#include <QString>
#include <QStringList>
#include <QImage>
#include <memory>

class DicomModel {
public:
    DicomModel() = default;

    bool load(const std::string& path);
    bool isValid() const;

    double window() const { return window_; }
    double level() const { return level_; }
    void adjustWindowLevel(double w, double l);

    QString tag(const DcmTagKey& key);
    QStringList overlayText();

    QImage image() const;

private:
    QImage dicomToQImage() const;

    DcmFileFormat dicomFile;
    std::unique_ptr<DicomImage> dicom;

    double window_ = 0;
    double level_ = 0;
    
};
