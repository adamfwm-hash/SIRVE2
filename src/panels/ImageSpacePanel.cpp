#include <App/panels/ImageSpacePanel.h>
#include <App/data/DataCube.h>

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QSlider>
#include <QImage>
#include <QPixmap>
#include <QResizeEvent>
#include <algorithm>
#include <cmath>
#include <limits>
#include <armadillo>

// Clean version: no Unicode or non-ASCII characters

namespace {
    static QImage toGray8(const arma::Mat<double>& m) {
        const int rows = static_cast<int>(m.n_rows);
        const int cols = static_cast<int>(m.n_cols);
        if (rows <= 0 || cols <= 0) return {};

        double mn = std::numeric_limits<double>::infinity();
        double mx = -std::numeric_limits<double>::infinity();

        if (!m.is_empty()) {
            mn = m.min();
            mx = m.max();
        }
        if (!std::isfinite(mn) || !std::isfinite(mx) || mx <= mn) {
            mn = 0.0; mx = 1.0;
        }
        const double scale = 255.0 / (mx - mn);

        QImage img(cols, rows, QImage::Format_Grayscale8);
        for (int r = 0; r < rows; ++r) {
            uchar* line = img.scanLine(r);
            for (int c = 0; c < cols; ++c) {
                const double v = m(r, c);
                const int u = std::clamp(static_cast<int>(std::lround((v - mn) * scale)), 0, 255);
                line[c] = static_cast<uchar>(u);
            }
        }
        return img;
    }
}

class ImageSpacePanel::Impl {
public:
    QLabel* imageLabel = nullptr;
    QSlider* zSlider = nullptr;
    DataCube cube;
    int currentSlice = 0;

    void updateView(QWidget* host) {
        if (cube.empty() || cube.depth() == 0) {
            if (imageLabel) {
                imageLabel->setText("No image data");
                imageLabel->setAlignment(Qt::AlignCenter);
            }
            return;
        }

        const int depth = static_cast<int>(cube.depth());
        if (currentSlice < 0) currentSlice = 0;
        if (currentSlice >= depth) currentSlice = depth - 1;

        arma::Mat<double> frame = cube.sliceZ(static_cast<std::uint64_t>(currentSlice));
        QImage img = toGray8(frame);
        if (img.isNull()) {
            imageLabel->setText("Invalid image slice");
            imageLabel->setAlignment(Qt::AlignCenter);
            return;
        }
        imageLabel->setPixmap(QPixmap::fromImage(img).scaled(
            imageLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
};

ImageSpacePanel::ImageSpacePanel(QWidget* parent)
    : QWidget(parent)
    , impl_(new Impl) {

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(6);

    impl_->imageLabel = new QLabel("No image data", this);
    impl_->imageLabel->setAlignment(Qt::AlignCenter);
    impl_->imageLabel->setMinimumSize(160, 120);
    impl_->imageLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    layout->addWidget(impl_->imageLabel);

    impl_->zSlider = new QSlider(Qt::Horizontal, this);
    impl_->zSlider->setRange(0, 0);
    impl_->zSlider->setValue(0);
    layout->addWidget(impl_->zSlider);

    setLayout(layout);

    connect(impl_->zSlider, &QSlider::valueChanged, this, [this](int v) {
        impl_->currentSlice = v;
        impl_->updateView(this);
        emit currentSliceChanged(v);
        });

    impl_->updateView(this);
}

ImageSpacePanel::~ImageSpacePanel() = default;

void ImageSpacePanel::setDataCube(const DataCube & cube) {
    impl_->cube = cube;

    const int depth = static_cast<int>(impl_->cube.depth());
    if (depth > 0) {
        impl_->zSlider->setRange(0, depth - 1);
        impl_->zSlider->setValue(0);
        impl_->currentSlice = 0;
    }
    else {
        impl_->zSlider->setRange(0, 0);
        impl_->zSlider->setValue(0);
        impl_->currentSlice = 0;
    }
    impl_->updateView(this);
}

void ImageSpacePanel::resizeEvent(QResizeEvent * e) {
    QWidget::resizeEvent(e);
    impl_->updateView(this);
}