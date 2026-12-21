#include "torch_tensor.hpp"

#include <cstring>
#include <stdexcept>

namespace cgfd2d {
namespace bindings {

TensorView::TensorView(const py::handle& obj, const char* name) {
  if (!is_tensor_like(obj)) {
    throw std::runtime_error(std::string(name) +
                             ": expected a torch.Tensor");
  }
  // py::array::ensure accepts a torch tensor through its array interface and
  // returns a view sharing the tensor storage.
  py::array arr = py::array::ensure(obj);
  if (!arr) {
    throw std::runtime_error(std::string(name) +
                             ": failed to obtain array view of tensor");
  }
  if (!arr.dtype().is(py::dtype::of<float>())) {
    throw std::runtime_error(std::string(name) +
                             ": tensor must have dtype torch.float32");
  }
  if (!(arr.flags() & py::array::c_style)) {
    throw std::runtime_error(std::string(name) +
                             ": tensor must be contiguous");
  }
  array_ = arr;
  shape_.assign(arr.shape(), arr.shape() + arr.ndim());
  data_ = static_cast<const float*>(arr.data());
}

int64_t TensorView::size() const {
  int64_t n = 1;
  for (int64_t d : shape_) n *= d;
  return n;
}

IntTensorView::IntTensorView(const py::handle& obj, const char* name) {
  if (!is_tensor_like(obj)) {
    throw std::runtime_error(std::string(name) +
                             ": expected a torch.Tensor");
  }
  py::array arr = py::array::ensure(obj);
  if (!arr || !arr.dtype().is(py::dtype::of<int32_t>())) {
    throw std::runtime_error(std::string(name) +
                             ": tensor must have dtype torch.int32");
  }
  if (!(arr.flags() & py::array::c_style)) {
    throw std::runtime_error(std::string(name) +
                             ": tensor must be contiguous");
  }
  array_ = arr;
  shape_.assign(arr.shape(), arr.shape() + arr.ndim());
  data_ = static_cast<const int*>(arr.data());
}

int64_t IntTensorView::size() const {
  int64_t n = 1;
  for (int64_t d : shape_) n *= d;
  return n;
}

bool is_tensor_like(const py::handle& obj) {
  return py::hasattr(obj, "__dlpack__") || py::hasattr(obj, "__array__") ||
         py::isinstance<py::array>(obj);
}

void check_2d_tensor(const TensorView& tensor, int64_t rows, int64_t cols,
                     const char* name) {
  if (tensor.ndim() != 2 || tensor.shape(0) != rows ||
      tensor.shape(1) != cols) {
    throw std::runtime_error(
        std::string(name) + ": expected shape (" + std::to_string(rows) +
        ", " + std::to_string(cols) + ")");
  }
}

std::vector<float> tensor_to_vec(const py::handle& obj, const char* name) {
  TensorView view(obj, name);
  const float* ptr = view.data();
  return std::vector<float>(ptr, ptr + view.size());
}

namespace {
py::object torch_as_tensor() {
  static py::object* fn =
      new py::object(py::module_::import("torch").attr("as_tensor"));
  return *fn;
}
} // namespace

py::object vec_to_tensor(std::vector<float>&& data,
                         const std::vector<int64_t>& shape) {
  int64_t expected = 1;
  for (int64_t d : shape) expected *= d;
  if (expected != static_cast<int64_t>(data.size())) {
    throw std::runtime_error("vec_to_tensor: data/shape size mismatch");
  }
  py::array_t<float> arr(shape);
  if (!data.empty()) {
    std::memcpy(arr.mutable_data(), data.data(), data.size() * sizeof(float));
  }
  return torch_as_tensor()(arr);
}

py::object vec_to_tensor(const std::vector<float>& data,
                         const std::vector<int64_t>& shape) {
  return vec_to_tensor(std::vector<float>(data), shape);
}

} // namespace bindings
} // namespace cgfd2d
