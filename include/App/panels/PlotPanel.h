#pragma once
#include <QWidget>
#include <optional>
class QTabWidget; class JKQTPlotter; class JKQTPXYScatterGraph; struct OSMSensorData; struct OSMTrackData;

class PlotPanel : public QWidget {
    Q_OBJECT
public:
    explicit PlotPanel(QWidget* parent = nullptr);
    ~PlotPanel() override;

    void populateFromOSM(const OSMSensorData& sensor, const std::optional<OSMTrackData>& tracks);
    void setXRange(int start, int stop);
signals:
    void viewRangeChanged(int start, int stop);
private:
    QTabWidget* tabs_{};
    JKQTPlotter* pltEl_{}, * pltAz_{}, * pltCounts_{};
    void fillElevation(const OSMSensorData& s, const std::optional<OSMTrackData>& t);
    void fillAzimuth(const OSMSensorData& s, const std::optional<OSMTrackData>& t);
    void fillCounts(const std::optional<OSMTrackData>& t);
};