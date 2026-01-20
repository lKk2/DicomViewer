#include "model/DicomModel.h"
#include <algorithm>
#include <cstring>

bool DicomModel::load(const std::string& path) {
    if (dicomFile.loadFile(path.c_str()).bad())
        return false;

    dicom.reset(new DicomImage(path.c_str()));
    if (!dicom || dicom->getStatus() != EIS_Normal) {
        dicom.reset();
        return false;
    }

    if (dicom->getPhotometricInterpretation() == EPI_Monochrome1)
        dicom->setPolarity(EPP_Reverse);

    dicom->setMinMaxWindow();
    dicom->getWindow(window_, level_);

    return true;
}

bool DicomModel::isValid() const {
    return dicom != nullptr;
}

void DicomModel::adjustWindowLevel(double w, double l) {
    if (!dicom) return;

    window_ = std::max(w, 1.0);
    level_ = l;
    dicom->setWindow(window_, level_);
}

QString DicomModel::tag(const DcmTagKey& key) {
    DcmDataset* ds = dicomFile.getDataset();
    if (!ds) return "N/A";

    OFString value;
    if (ds->findAndGetOFString(key, value).good())
        return QString::fromLatin1(value.c_str());

    return "N/A";
}

QStringList DicomModel::overlayText() {
    QStringList lines;
    lines << "Paciente: " + tag(DCM_PatientName);
    lines << "ID: " + tag(DCM_PatientID);
    lines << "Sexo: " + tag(DCM_PatientSex);
    lines << "Nascimento: " + tag(DCM_PatientBirthDate);
    lines << "";
    lines << "Estudo: " + tag(DCM_StudyDescription);
    lines << "Série: " + tag(DCM_SeriesDescription);
    lines << "Modalidade: " + tag(DCM_Modality);
    lines << "Data: " + tag(DCM_StudyDate);
    lines << "";
    lines << "[P] Mostrar/Ocultar informações";
    return lines;
}

QImage DicomModel::image() const {
    if (!dicom) return QImage();
    return dicomToQImage();
}

QImage DicomModel::dicomToQImage() const {
    if (!dicom) return QImage();

    const int w = dicom->getWidth();
    const int h = dicom->getHeight();
    if (w <= 0 || h <= 0) return QImage();

    const EP_Interpretation pi = dicom->getPhotometricInterpretation();

    if (pi == EPI_Monochrome1 || pi == EPI_Monochrome2) {
        const Uint8* data = static_cast<const Uint8*>(dicom->getOutputData(8));
        if (!data) return QImage();

        QImage img(w, h, QImage::Format_Grayscale8);

        for (int y = 0; y < h; ++y) {
            memcpy(img.scanLine(y), data + y * w, w);
        }

        return img;
    }

    if (pi == EPI_RGB) {
        const Uint8* data = static_cast<const Uint8*>(dicom->getOutputData(8));
        if (!data) return QImage();

        QImage img(w, h, QImage::Format_RGB888);
        const int stride = w * 3;

        for (int y = 0; y < h; ++y) {
            memcpy(img.scanLine(y), data + y * stride, stride);
        }

        return img;
    }

    return QImage();
}
