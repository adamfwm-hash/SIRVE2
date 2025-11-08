#pragma once
#include <string>
#include <optional>
#include "App/osm/OSMTypes.h"
#include "App/io/ABIRReader.h"

struct OSMIngestResult { OSMSensorData sensor; std::optional<OSMTrackData> tracks; };

class OSMIngest {
public:
    static OSMIngestResult LoadAuto(const std::string& path);
    static std::optional<std::pair<int, int>> PeekDimensions(const std::string& path); // {cols, rows}
private:
    static ABPFileType DetectType(const std::string& path);
};