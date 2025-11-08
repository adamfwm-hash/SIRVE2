#pragma once

#include <QWidget>

class DataCube;
class QSlider;
class JKQTPlotter;

class ImageSpacePanel : public QWidget {
    Q_OBJECT
public:
    explicit ImageSpacePanel(QWidget* parent = nullptr);
    ~ImageSpacePanel();

    void setDataCube(const DataCube& cube);

signals:
    void currentSliceChanged(int z);

protected:
    void resizeEvent(class QResizeEvent* e) override;

private:
    class Impl; // PIMPL keeps compile times snappy
    Impl* impl_;
};