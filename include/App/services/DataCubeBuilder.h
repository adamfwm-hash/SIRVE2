#pragma once
#include <App/data/DataCube.h>
#include <cstddef>

typedef bool(*GetSliceFn)(std::size_t z, double* out, std::size_t w, std::size_t h, void* user);

class DataCubeBuilder {
public:
    static DataCube build(std::size_t w, std::size_t h, std::size_t depth,
        GetSliceFn fetch, void* user);
};