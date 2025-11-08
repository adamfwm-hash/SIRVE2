#include "App/panels/PlotPanel.h"
#include "App/osm/OSMTypes.h"
#include <QTabWidget>
#include <QVBoxLayout>
#include <JKQTPlotter.h>
#include <graphs/jkqtpscatter.h>

static JKQTPXYScatterGraph* addSeries(JKQTPlotter* plot,
    const std::vector<double>& x,
    const std::vector<double>& y,
    const char* title) {
    auto* ds = plot->getDatastore();
    auto xid = ds->addCopiedColumn(x, "x");
    auto yid = ds->addCopiedColumn(y, "y");
    auto* g = new JKQTPXYScatterGraph(plot->getPlotter());
    g->setXColumn(xid); g->setYColumn(yid); g->setTitle(title);
    plot->addGraph(g); return g;
}

static JKQTPXYScatterGraph* addSeries(JKQTPlotter* plot,
    const std::vector<uint16_t>& x,
    const std::vector<double>& y,
    const char* title) {
    auto* ds = plot->getDatastore();
    auto xid = ds->addCopiedColumn(x, "x");
    auto yid = ds->addCopiedColumn(y, "y");
    auto* g = new JKQTPXYScatterGraph(plot->getPlotter());
    g->setXColumn(xid); g->setYColumn(yid); g->setTitle(title);
    g->setSymbolType(JKQTPGraphSymbols::JKQTPFilledCircle);
    g->setSymbolSize(4);
    plot->addGraph(g); 
    return g;
}


PlotPanel::PlotPanel(QWidget* parent) : QWidget(parent) {
    auto* L = new QVBoxLayout(this);
    tabs_ = new QTabWidget(this);
    pltEl_ = new JKQTPlotter(this); tabs_->addTab(pltEl_, tr("Elevation"));
    pltAz_ = new JKQTPlotter(this); tabs_->addTab(pltAz_, tr("Azimuth"));
    pltCounts_ = new JKQTPlotter(this); tabs_->addTab(pltCounts_, tr("Sum Rel Counts"));
    L->addWidget(tabs_);
    setLayout(L);
}

PlotPanel::~PlotPanel() = default;

void PlotPanel::populateFromOSM(const OSMSensorData & s, const std::optional<OSMTrackData>&t) {
    // clear plots (simple approach: recreate widgets if needed)
    // For now, just add series; future: implement clear.
    fillElevation(s, t);
    fillAzimuth(s, t);
    fillCounts(t);
}

void PlotPanel::fillElevation(const OSMSensorData & s, const std::optional<OSMTrackData>&t) {
    addSeries(pltEl_, s.frameIndex, s.boresightElevation, "Boresight Elev");
    if (t) {
        for (const auto& tr : t->tracks) { std::string title = "Track " + std::to_string(tr.trackId) + " Elev";  addSeries(pltEl_, tr.frameIndex, tr.trackElevation, title.c_str()); }
    }
    pltEl_->zoomToFit(); pltEl_->redrawPlot();
}

void PlotPanel::fillAzimuth(const OSMSensorData & s, const std::optional<OSMTrackData>&t) {
    addSeries(pltAz_, s.frameIndex, s.boresightAzimuth, "Boresight Az");
    if (t) {
        for (const auto& tr : t->tracks) { std::string title = "Track " + std::to_string(tr.trackId) + " Az"; addSeries(pltAz_, tr.frameIndex, tr.trackAzimuth, title.c_str()); }
    }
    pltAz_->zoomToFit(); pltAz_->redrawPlot();
}

void PlotPanel::fillCounts(const std::optional<OSMTrackData>&t) {
    if (!t) return;
    for (const auto& tr : t->tracks) {
        std::string title = "Track " + std::to_string(tr.trackId) + " Counts";
        addSeries(pltCounts_, tr.frameIndex, tr.sumRelativeCounts, title.c_str());
    }
    pltCounts_->zoomToFit(); pltCounts_->redrawPlot();
}

void PlotPanel::setXRange(int /*start*/, int /*stop*/) {
    // TODO: use JKQTPlotter axis API to limit x-range for all tabs, then redraw
}