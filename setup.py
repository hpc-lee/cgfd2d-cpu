from setuptools import Extension, find_packages, setup

import pybind11

ext_modules = [
    Extension(
        "cgfd2d_cpu",
        sources=[
            "src_cpp/fd_operators.cpp",
            "src_cpp/grid.cpp",
            "src_cpp/medium.cpp",
            "src_cpp/media_discretize.cpp",
            "src_cpp/source.cpp",
            "src_cpp/boundary.cpp",
            "src_cpp/solver.cpp",
            "src_cpp/pybind_module.cpp",
        ],
        include_dirs=[
            "src_cpp/include",
            pybind11.get_include(),
        ],
        language="c++",
        extra_compile_args=["-std=c++17", "-O3"],
    )
]

setup(
    name="cgfd2d",
    version="0.1.0",
    description="2D curvilinear-grid elastic wave simulator (CPU, Python + C++)",
    packages=find_packages(),
    ext_modules=ext_modules,
    python_requires=">=3.8",
)
