#include "App/controllers/IngestController.h"
#include "App/io/ABIRReader.h"
#include <stdexcept>

DataCube IngestController::loadFrames(int start, int stop) const {
    if (!hasABP()) throw std::runtime_error("ABP dimensions unknown. Load ABP image first.");
    if (start < 0 || stop < start) throw std::runtime_error("Invalid frame range");
    const int count = stop - start + 1;
    const int W = dims_->first, H = dims_->second;

    ABIRReader r;
    if (!r.Open(abpPath_.toStdString().c_str(), {}))
        throw std::runtime_error("Failed to open ABP image");

    DataCube cube(W, H, size_t(count));
    // TODO: Replace with your ABIRReader frame IO
    for (int i = 0; i < count; ++i) {
        arma::mat m = cube.cube().slice((arma::uword)i);
        for (int y = 0; y < H; ++y) for (int x = 0; x < W; ++x) m(y, x) = std::sin(0.02 * x) + std::cos(0.02 * y) + 0.1 * i;
    }
    return cube;
}