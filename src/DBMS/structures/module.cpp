#include "hnsw.h"
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/numpy.h>

namespace py = pybind11;

PYBIND11_MODULE(hnsw, m) {
    m.doc() = "HNSW - Hierarchical Navigable Small World";

    py::class_<HNSW>(m, "create")
        .def(py::init<unsigned short, unsigned short, unsigned short, float>(),
            py::arg("dimension"),
            py::arg("n_candidates") = 100,
            py::arg("avg_connections") = 16,
            py::arg("level_factor") = -1)

        .def("insert", [](HNSW &self, py::array_t<double, py::array::c_style | py::array::forcecast> query) {
            py::buffer_info buf = query.request();
            if (buf.ndim != 1)
                throw std::runtime_error("Se esperaba un array 1D");
            self.insert(static_cast<double*>(buf.ptr));
        }, py::arg("query"))

        .def("searchKNN", [](HNSW &self, py::array_t<double, py::array::c_style | py::array::forcecast> query, unsigned short k) {
            py::buffer_info buf = query.request();
            if (buf.ndim != 1)
                throw std::runtime_error("Se esperaba un array 1D");
            return self.searchKNN(static_cast<double*>(buf.ptr), k);
        }, py::arg("query"), py::arg("k_neighbors"))

        .def("print", &HNSW::print);
}