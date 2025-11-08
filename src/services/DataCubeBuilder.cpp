#include <App/services/DataCubeBuilder.h>
#include <cstring>


DataCube DataCubeBuilder::build(std::size_t w, std::size_t h, std::size_t depth,
	GetSliceFn fetch, void* user) {
	DataCube cube(w, h, depth);
	for (std::size_t k = 0; k < depth; ++k) {
		arma::mat m = cube.cube().slice(k); // view HxW
		if (!fetch(k, m.memptr(), w, h, user)) {
			// if fetch fails, leave zeros or break
		}
	}
	return cube;
}