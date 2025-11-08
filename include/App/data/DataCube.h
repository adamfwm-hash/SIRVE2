#pragma once
#include <armadillo>
#include <cstdint>

class DataCube {
public:
    // NEW: allow constructing an empty cube so panels can default-construct
    DataCube() = default;

    // existing ctor
    DataCube(std::uint64_t width, std::uint64_t height, std::uint64_t frames);

    // slice accessor (copy out a 2D slice)
    arma::Mat<double> sliceZ(std::uint64_t z) const;

    // NEW: dimension helpers expected by UI code
    std::uint64_t width()  const;  // cols
    std::uint64_t height() const;  // rows
    std::uint64_t depth()  const;  // slices (frames)

    // NEW: convenience
    bool empty() const;
    void resize(std::uint64_t width, std::uint64_t height, std::uint64_t frames);

    // direct access if you need it
    arma::Cube<double>& cube() { return cube_; }
    const arma::Cube<double>& cube() const { return cube_; }

private:
    // Note: arma::Cube is [rows, cols, slices] = [height, width, depth]
    arma::Cube<double> cube_;
};
