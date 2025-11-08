#pragma once
#include <QMainWindow>
class ImageSpacePanel; class PlotPanel; class ControlInfoStatusPanel; class IngestController;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;
private:
    ImageSpacePanel* imagePanel_{};
    PlotPanel* plotPanel_{};
    ControlInfoStatusPanel* controlPanel_{};
    IngestController* ingest_{};

    void buildUi();
    void createMenus();

    // actions
    void onOpenOSM();      // picks *.abpOsm
    void onOpenABP();      // picks *.abp, *.abpImage
    void onLoadFrames();   // reads ABP range -> ImageSpacePanel

    // helpers
    void applySplitterStyle();
};