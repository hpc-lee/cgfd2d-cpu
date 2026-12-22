from pathlib import Path

from setuptools import Extension, find_packages, setup

import os

import pybind11


def _read_version():
    namespace = {}
    version_file = Path(__file__).with_name("cgfd2d") / "_version.py"
    exec(version_file.read_text(encoding="utf-8"), namespace)
    return namespace["__version__"]

compile_args = ["-std=c++17", "-O3", "-fno-math-errno", "-flto"]
link_args = ["-flto"]
include_dirs = [
    "src_cpp/include",
    pybind11.get_include(),
]
define_macros = []

if os.environ.get("CGFD2D_NATIVE") == "1":
    compile_args.extend(["-march=native", "-ffp-contract=off"])

ext_modules = [
    Extension(
        "cgfd2d._core",
        sources=[
            "src_cpp/medium/medium.cpp",
            "src_cpp/medium/media_geometry.cpp",
            "src_cpp/medium/media_convert.cpp",
            "src_cpp/medium/media_eval.cpp",
            "src_cpp/medium/media_grid.cpp",
            "src_cpp/boundary/boundary.cpp",
            "src_cpp/solver/kernels.cpp",
            "src_cpp/solver/simulation.cpp",
            "src_cpp/solver/simulation_halo.cpp",
            "src_cpp/solver/simulation_rk.cpp",
            "src_cpp/solver/simulation_sampling.cpp",
            "src_cpp/bindings/converters.cpp",
            "src_cpp/bindings/torch_tensor.cpp",
            "src_cpp/bindings/module.cpp",
        ],
        include_dirs=include_dirs,
        language="c++",
        define_macros=define_macros,
        extra_compile_args=compile_args,
        extra_link_args=link_args,
    )
]

setup(
    name="cgfd2d",
    version=_read_version(),
    description="2D curvilinear-grid elastic wave simulator",
    packages=find_packages(),
    ext_modules=ext_modules,
    python_requires=">=3.8",
)
