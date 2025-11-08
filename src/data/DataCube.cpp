#include "App/data/DataCube.h"

DataCube::DataCube(std::uint64_t width, std::uint64_t height, std::uint64_t frames)
    : cube_(static_cast<arma::uword>(height),
        static_cast<arma::uword>(width),
        static_cast<arma::uword>(frames),
        arma::fill::zeros) {}

arma::Mat<double> DataCube::sliceZ(std::uint64_t z) const {
    const arma::uword iz = static_cast<arma::uword>(z);
    return (iz < cube_.n_slices) ? cube_.slice(iz) : arma::Mat<double>{};
}

std::uint64_t DataCube::width()  const { return static_cast<std::uint64_t>(cube_.n_cols); }
std::uint64_t DataCube::height() const { return static_cast<std::uint64_t>(cube_.n_rows); }
std::uint64_t DataCube::depth()  const { return static_cast<std::uint64_t>(cube_.n_slices); }

bool DataCube::empty() const { return cube_.is_empty(); }

void DataCube::resize(std::uint64_t width, std::uint64_t height, std::uint64_t frames) {
    cube_.set_size(static_cast<arma::uword>(height),
        static_cast<arma::uword>(width),
        static_cast<arma::uword>(frames));
    cube_.zeros();
}
