from setuptools import Extension, find_packages, setup

import os

import pybind11

compile_args = ["-std=c++17", "-O3", "-fno-math-errno", "-flto"]
link_args = ["-flto"]
if os.environ.get("CGFD2D_NATIVE") == "1":
    compile_args.extend(["-march=native", "-ffp-contract=off"])

ext_modules = [
    Extension(
        "cgfd2d_cpu",
        sources=[
            "src_cpp/core/fd_operators.cpp",
            "src_cpp/core/grid.cpp",
            "src_cpp/medium/medium.cpp",
            "src_cpp/medium/medium_gmb.cpp",
            "src_cpp/medium/media_geometry.cpp",
            "src_cpp/medium/media_convert.cpp",
            "src_cpp/medium/media_eval.cpp",
            "src_cpp/medium/media_layer.cpp",
            "src_cpp/medium/media_grid.cpp",
            "src_cpp/medium/media_dispatch.cpp",
            "src_cpp/source/wavelets.cpp",
            "src_cpp/source/source_build.cpp",
            "src_cpp/boundary/boundary.cpp",
            "src_cpp/solver/kernels.cpp",
            "src_cpp/solver/simulation.cpp",
            "src_cpp/bindings/converters.cpp",
            "src_cpp/bindings/module.cpp",
        ],
        include_dirs=[
            "src_cpp/include",
            pybind11.get_include(),
        ],
        language="c++",
        extra_compile_args=compile_args,
        extra_link_args=link_args,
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
