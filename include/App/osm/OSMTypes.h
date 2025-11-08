#pragma once
#include <cstdint>
#include <vector>
#include <optional>

struct OSMSensorData {
    std::vector<uint16_t> frameIndex;
    std::vector<double> frameTime, julianDate, secondsPastMidnight;
    std::vector<double> iFovX, iFovY;
    std::vector<double> boresightAzimuth, boresightElevation;
    size_t size() const { return frameTime.size(); }
    void reserve(size_t n) {
        frameTime.reserve(n); julianDate.reserve(n); secondsPastMidnight.reserve(n);
        iFovX.reserve(n); iFovY.reserve(n); boresightAzimuth.reserve(n); boresightElevation.reserve(n);
    }
};

struct OSMTrackSeries {
    uint32_t trackId = 0, bandId = 0;
    std::vector<uint16_t> frameIndex;
    std::vector<double> frameTime, julianDate, secondsPastMidnight, secondsPastEpoch;
    std::vector<uint32_t> roiBLX, roiBLY, roiURX, roiURY;
    std::vector<double> semiMajorAxis, semiMinorAxis, orientationAngle;
    std::vector<double> maxX, maxY, frameStabilizeX, frameStabilizeY, stableFrameShiftX, stableFrameShiftY;
    std::vector<double> centroidX, centroidY, centroidVarianceX, centroidVarianceY;
    std::vector<double> trackAzimuth, trackElevation; std::vector<uint32_t> numPixels;
    std::vector<double> peakIrradiance, meanIrradiance, sumIrradiance, sumRelativeCounts;
    std::vector<uint64_t> sumCounts, peakCounts; std::vector<uint32_t> bandIds; std::vector<double> measurementTime;
    void reserve(size_t n) { frameTime.reserve(n); julianDate.reserve(n); secondsPastMidnight.reserve(n); secondsPastEpoch.reserve(n); }
};

struct OSMTrackData {
    std::vector<OSMTrackSeries> tracks;
    OSMTrackSeries* findOrCreate(uint32_t id) { for (auto& t : tracks) if (t.trackId == id) return &t; tracks.push_back({}); tracks.back().trackId = id; return &tracks.back(); }
};

struct UserTrackSeries {
    uint32_t trackId = 0; std::vector<double> frameTime, julianDate, secondsPastMidnight, secondsPastEpoch;
    std::vector<uint16_t> frameIndex;
    std::vector<uint32_t> roiBLX, roiBLY, roiURX, roiURY; std::vector<double> maxX, maxY, centroidX, centroidY, trackAzimuth, trackElevation;
    std::vector<uint32_t> numPixels; std::vector<double> peakIrradiance, meanIrradiance, sumIrradiance, sumRelativeCounts; std::vector<uint64_t> sumCounts, peakCounts; std::vector<uint32_t> bandId;
    void reserve(size_t n) { frameTime.reserve(n); }
};

struct UserTrackData { std::vector<UserTrackSeries> tracks; };