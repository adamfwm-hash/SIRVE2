#pragma once
#include <QString>
#include <optional>
#include <utility>
#include "App/io/OSMIngest.h"
#include "App/services/DataCubeBuilder.h"

class IngestController {
public:
    void setOSM(const QString& path) { osmPath_ = path; osm_ = OSMIngest::LoadAuto(path.toStdString()); }
    void setABP(const QString& path) {
        abpPath_ = path; dims_.reset();
        try { auto d = OSMIngest::PeekDimensions(path.toStdString()); dims_ = d; }
        catch (...) { dims_.reset(); }
    }
    const std::optional<OSMIngestResult>& osm() const { return osm_; }
    std::optional<std::pair<int, int>> dims() const { return dims_; }
    bool hasOSM() const { return osm_.has_value(); }
    bool hasABP() const { return dims_.has_value(); }

    DataCube loadFrames(int start, int stop) const; // builds a DataCube from ABP

    const QString& osmPath() const { return osmPath_; }
    const QString& abpPath() const { return abpPath_; }
private:
    QString osmPath_, abpPath_;
    std::optional<OSMIngestResult> osm_;
    std::optional<std::pair<int, int>> dims_;
};