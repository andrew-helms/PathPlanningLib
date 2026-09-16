from conan import ConanFile
from conan.tools.build import check_min_cppstd
from conan.tools.files import copy
from conan.tools.cmake import cmake_layout, CMake
import os


class path_planning_libRecipe(ConanFile):
    name = "path_planning_lib"
    version = "0.0.1"

    # Optional metadata
    license = "<Put the package license here>"
    author = "Andrew Helms helmsandrew3@gmail.com"
    url = "https://github.com/andrew-helms/PathPlanningLib"
    description = "Library for a generic path planner."
    topics = ("Path Planning", "AStar", "Dijkstras")

    settings = "os", "compiler", "build_type", "arch"

    generators = "CMakeToolchain", "CMakeDeps"

    # Sources are located in the same place as this recipe, copy them to the recipe
    # This is wrong, needs build and install the outputs of PlannerTemplate and Implementations libraries
    exports_sources = "include/*", "test/*"

    no_copy_source = True

    package_type = "header-library"

    def requirements(self):
        self.test_requires("gtest/1.18.0")

    def validate(self):
        check_min_cppstd(self, 20)

    def layout(self):
        cmake_layout(self)

    def build(self):
        if not self.conf.get("tools.build:skip_test", default=False):
            cmake = CMake(self)
            cmake.configure(build_script_folder="test")
            cmake.build()
            self.run(os.path.join(self.cpp.build.bindir, "test_path_planning"))

    def package(self):
        copy(self, "*.h", self.source_folder, self.package_folder)

    def package_info(self):
        self.cpp_info.libs = []
        self.cpp_info.bins = []

    def package_id(self):
        self.info.clear()

