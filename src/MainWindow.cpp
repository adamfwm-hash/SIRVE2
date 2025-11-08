#include "App/MainWindow.h"
#include "App/panels/ImageSpacePanel.h"
#include "App/panels/PlotPanel.h"
#include "App/panels/ControlInfoStatusPanel.h"
#include "App/controllers/IngestController.h"
#include "App/services/DataCubeBuilder.h"

#include <QDockWidget>
#include <QVBoxLayout>
#include <QFileDialog>
#include <QMenuBar>
#include <QApplication>
#include <QScreen>
#include <QMessageBox>
#include <QStatusBar> 
#include <cmath>

static bool makeDemoSlice(std::size_t z, double* out, std::size_t w, std::size_t h, void*) {
    for (std::size_t y = 0; y < h; ++y) for (std::size_t x = 0; x < w; ++x) {
        double dx = (double)x - (double)w / 2.0; double dy = (double)y - (double)h / 2.0; double r = std::sqrt(dx * dx + dy * dy);
        out[y * w + x] = std::sin(0.1 * r + 0.2 * (double)z);
    }
    return true;
}

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) { buildUi(); }
MainWindow::~MainWindow() = default;

void MainWindow::buildUi() {
    ingest_ = new IngestController();

    // Allow multi-level docking and resizable splitters
    setDockNestingEnabled(true);

    // Create docks
    auto* imageDock = new QDockWidget(tr("Image Space"), this);
    imagePanel_ = new ImageSpacePanel(imageDock);
    imageDock->setWidget(imagePanel_);
    imageDock->setFeatures(QDockWidget::DockWidgetMovable | QDockWidget::DockWidgetFloatable);
    addDockWidget(Qt::LeftDockWidgetArea, imageDock);

    auto* plotDock = new QDockWidget(tr("Plots"), this);
    plotPanel_ = new PlotPanel(plotDock);
    plotDock->setWidget(plotPanel_);
    plotDock->setFeatures(QDockWidget::DockWidgetMovable | QDockWidget::DockWidgetFloatable);
    addDockWidget(Qt::RightDockWidgetArea, plotDock);

    // Put Image and Plots side-by-side, then we’ll split vertically for the bottom panel
    // (You already added them to Left/Right; this just ensures two columns exist.)
    // Optional: tabify if you prefer one column:
    // tabifyDockWidget(imageDock, plotDock);

    // Bottom control dock (will share vertical splitter with the left column)
    controlPanel_ = new ControlInfoStatusPanel(this);
    auto* bottomDock = new QDockWidget(tr("Control / Info / Status"), this);
    bottomDock->setWidget(controlPanel_);
    bottomDock->setFeatures(QDockWidget::DockWidgetMovable | QDockWidget::DockWidgetFloatable);

    // Attach the bottom dock by splitting the LEFT column vertically.
    // This ensures a real splitter appears between ImageSpace and the bottom dock.
    splitDockWidget(imageDock, bottomDock, Qt::Vertical);

    // Give the bottom dock a reasonable starting size (e.g., ~25% of the column)
    // These sizes are *relative weights*, not pixels.
    resizeDocks({ imageDock, bottomDock }, { 3, 1 }, Qt::Vertical);

    // Optional: keep the bottom dock from ballooning by hinting a modest minimum
    bottomDock->setMinimumHeight(120);
    bottomDock->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);

    // Demo cube so the image panel shows content
    auto demo = DataCubeBuilder::build(256, 192, 40, &makeDemoSlice, nullptr);
    imagePanel_->setDataCube(demo);

    createMenus();

    connect(controlPanel_, &ControlInfoStatusPanel::loadFramesRequested, this, &MainWindow::onLoadFrames);
    connect(controlPanel_, &ControlInfoStatusPanel::startStopEdited, this, [this](int s, int e) {
        if (plotPanel_) plotPanel_->setXRange(s, e);
        });

    // Ensure a status bar exists (required for showMessage calls)
    if (!statusBar()) setStatusBar(new QStatusBar(this));

    // Center & resize window
    if (auto* screen = QApplication::primaryScreen()) {
        const QRect g = screen->availableGeometry();
        const int w = int(g.width() * 2.0 / 3.0), h = int(g.height() * 0.9);
        setGeometry(g.x() + (g.width() - w) / 2,
            g.y() + (g.height() - h) / 2,
            w, h);
    }

    applySplitterStyle(); // see below
}

void MainWindow::createMenus() {
    auto* fileMenu = menuBar()->addMenu(tr("&File"));
    auto* actOpenOSM = fileMenu->addAction(tr("Load &OSM..."));
    auto* actOpenABP = fileMenu->addAction(tr("Load &ABP Image..."));
    fileMenu->addSeparator();
    auto* actQuit = fileMenu->addAction(tr("E&xit"));

    connect(actOpenOSM, &QAction::triggered, this, &MainWindow::onOpenOSM);
    connect(actOpenABP, &QAction::triggered, this, &MainWindow::onOpenABP);
    connect(actQuit, &QAction::triggered, this, &QWidget::close);
}

void MainWindow::onOpenOSM() {
    const QString path = QFileDialog::getOpenFileName(this, tr("Open OSM Binary"), {}, tr("OSM Files (*.abpOsm)"));
    if (path.isEmpty()) return;
    controlPanel_->setBusy(true);
    try {
        ingest_->setOSM(path);
        const auto& osm = ingest_->osm();
        const size_t n = osm ? osm->sensor.size() : 0;
        controlPanel_->setOSMStatus(QString("OSM: loaded (%1 frames)").arg(n));
        statusBar()->showMessage(tr("Loaded OSM: %1 (frames: %2)").arg(path).arg(n), 5000);
        if (plotPanel_ && osm) plotPanel_->populateFromOSM(osm->sensor, osm->tracks);
    }
    catch (const std::exception& ex) {
        QMessageBox::critical(this, tr("OSM Load Error"), QString::fromUtf8(ex.what()));
        controlPanel_->setOSMStatus("OSM: load failed");
    }
    controlPanel_->setBusy(false);
}

void MainWindow::onOpenABP() {
    const QString path = QFileDialog::getOpenFileName(this, tr("Open ABP Image"), {}, tr("ABP Files (*.abp *.abpImage);;All Files (*.*)"));
    if (path.isEmpty()) return;
    controlPanel_->setBusy(true);
    try {
        ingest_->setABP(path);
        auto dims = ingest_->dims();
        if (!dims) throw std::runtime_error("Could not determine ABP dimensions");
        controlPanel_->setABPStatus(QString("ABP: %1x%2").arg(dims->first).arg(dims->second));
        statusBar()->showMessage(tr("ABP ready: %1 (%2x%3)").arg(path).arg(dims->first).arg(dims->second), 5000);
    }
    catch (const std::exception& ex) {
        QMessageBox::critical(this, tr("ABP Load Error"), QString::fromUtf8(ex.what()));
        controlPanel_->setABPStatus("ABP: load failed");
    }
    controlPanel_->setBusy(false);
}

void MainWindow::onLoadFrames() {
    controlPanel_->setBusy(true);
    try {
        int s = controlPanel_->startFrame(); int e = controlPanel_->stopFrame();
        if (s < 0 || e < 0 || e < s) throw std::runtime_error("Invalid frame range");
        auto cube = ingest_->loadFrames(s, e); // builds a DataCube from ABP
        imagePanel_->setDataCube(cube);
        statusBar()->showMessage(tr("Loaded frames [%1..%2]").arg(s).arg(e), 3000);
    }
    catch (const std::exception& ex) {
        QMessageBox::critical(this, tr("Load Frames Error"), QString::fromUtf8(ex.what()));
    }
    controlPanel_->setBusy(false);
}

void MainWindow::applySplitterStyle() {
    // Wider, lightly shaded, hover-highlighted dock separators
    // Also style real QSplitters if you use any inside panels.
    const QString css =
        "QMainWindow::separator { background: #e6e6e6; width: 8px; height: 8px; }"
        "QMainWindow::separator:hover { background: #d0d0d0; }"
        "QSplitter::handle { background: #e6e6e6; }"
        "QSplitter::handle:hover { background: #d0d0d0; }";
    this->setStyleSheet(css); // apply to this window (scoped, safer than app-wide)
}