from pybind11.setup_helpers import Pybind11Extension
from setuptools import setup

setup(
    packages=[],  # the extension module is the whole package
    ext_modules=[
        Pybind11Extension(
            "path_planning_lib",
            ["python/bindings.cpp"],
            include_dirs=["include"],
            cxx_std=20,
        )
    ],
)
