#include "App/io/OSMIngest.h"
#include "App/io/ABIRReader.h"
#include "App/io/OSMReader.h"
#include <stdexcept>
#include <QString>

std::optional<std::pair<int, int>> OSMIngest::PeekDimensions(const std::string& path) {
    try {
        ABIRReader r;
        if (!r.Open(path.c_str(), {})) return std::nullopt;
        ABPFileType t = r.GetFileType();
        r.Close();
        switch (t) {
        case ABPFileType::ABP_D: return std::make_pair(1280, 720);
        case ABPFileType::ABP_B: return std::make_pair(640, 480);
        default: return std::nullopt;
        }
    }
    catch (...) {
        return std::nullopt;
    }
}

ABPFileType OSMIngest::DetectType(const std::string& path) {
    auto dims = PeekDimensions(path);
    if (!dims) return ABPFileType::UNKNOWN;
    auto [cols, rows] = *dims;
    if (cols == 1280 && rows == 720) return ABPFileType::ABP_D;
    if (cols == 640 && rows == 480) return ABPFileType::ABP_B;
    return ABPFileType::UNKNOWN;
}

OSMIngestResult OSMIngest::LoadAuto(const std::string& path) {
    OSMReader rdr; if (!rdr.Open(QString::fromStdString(path))) throw std::runtime_error("OSMIngest: cannot open file");
    ABPFileType type = ABPFileType::UNKNOWN; // determined later when ABP is chosen
    auto frames = rdr.ReadFrames(type);

    OSMIngestResult out;

    // reserve each field, not the struct
    const auto n = frames.size();
    out.sensor.frameIndex.reserve(n);
    out.sensor.frameTime.reserve(n);
    out.sensor.julianDate.reserve(n);
    out.sensor.secondsPastMidnight.reserve(n);
    out.sensor.iFovX.reserve(n);
    out.sensor.iFovY.reserve(n);
    out.sensor.boresightAzimuth.reserve(n);
    out.sensor.boresightElevation.reserve(n);

    int frameIndex = 0;
    for (const auto& f : frames) {
        const auto& d = f.data; // convenience alias
        out.sensor.frameIndex.push_back(frameIndex);
        out.sensor.frameTime.push_back(d.frame_time);
        out.sensor.julianDate.push_back(d.julian_date);
        out.sensor.secondsPastMidnight.push_back(d.seconds_past_midnight);
        out.sensor.iFovX.push_back(d.i_fov_x);
        out.sensor.iFovY.push_back(d.i_fov_y);

        if (d.az_el_boresight.size() >= 2) {
            out.sensor.boresightAzimuth.push_back(d.az_el_boresight[0]);
            out.sensor.boresightElevation.push_back(d.az_el_boresight[1]);
        }
        else {
            out.sensor.boresightAzimuth.push_back(0.0);
            out.sensor.boresightElevation.push_back(0.0);
        }

        if (d.num_tracks > 0) {
            if (!out.tracks) out.tracks.emplace(); // create on first use
            for (const auto& tr : d.track_data) {
                auto* ts = out.tracks->findOrCreate(tr.track_id);
                ts->frameIndex.push_back(frameIndex);
                ts->frameTime.push_back(d.frame_time);
                ts->julianDate.push_back(d.julian_date);
                ts->secondsPastMidnight.push_back(d.seconds_past_midnight);
                ts->secondsPastEpoch.push_back(d.seconds_past_midnight);

                ts->roiBLX.push_back(tr.roiBLX);
                ts->roiBLY.push_back(tr.roiBLY);
                ts->roiURX.push_back(tr.roiURX);
                ts->roiURY.push_back(tr.roiURY);

                ts->semiMajorAxis.push_back(tr.semi_major_axis);
                ts->semiMinorAxis.push_back(tr.semi_minor_axis);
                ts->orientationAngle.push_back(tr.orientation_angle);
                ts->maxX.push_back(tr.maxX);
                ts->maxY.push_back(tr.maxY);

                ts->frameStabilizeX.push_back(tr.frame_stabilize_x);
                ts->frameStabilizeY.push_back(tr.frame_stabilize_y);
                ts->stableFrameShiftX.push_back(tr.stable_frame_shift_x);
                ts->stableFrameShiftY.push_back(tr.stable_frame_shift_y);

                ts->centroidX.push_back(tr.centroid_x);
                ts->centroidY.push_back(tr.centroid_y);
                ts->centroidVarianceX.push_back(tr.centroid_variance_x);
                ts->centroidVarianceY.push_back(tr.centroid_variance_y);

                if (tr.az_el_track.size() >= 2) {
                    ts->trackAzimuth.push_back(tr.az_el_track[0]);
                    ts->trackElevation.push_back(tr.az_el_track[1]);
                }
                else {
                    ts->trackAzimuth.push_back(0.0);
                    ts->trackElevation.push_back(0.0);
                }

                ts->numPixels.push_back(tr.num_pixels);

                // bandIds / measurementTime / sumRelativeCounts if present
                ts->bandIds.push_back(tr.num_bands
                    ? (tr.ir_measurements.empty() ? 0u : tr.ir_measurements.front().band_id)
                    : 0u);
                ts->measurementTime.push_back(d.frame_time);

                // If your TrackData already has sum_relative_counts, use it; otherwise set 0.0
                ts->sumRelativeCounts.push_back(tr.ir_measurements.empty() ? 0.0 : tr.ir_measurements[0].ir_radiance[0]);
            }
        }
        frameIndex += 1;
    }
    return out;
}