cmake_minimum_required(VERSION 3.20)
project(newton-method
    VERSION 0.1.0
    LANGUAGES CXX
    DESCRIPTION "Newton's method optimization library"
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(NEWTON_BUILD_EXAMPLES "Build example programs" OFF)
option(NEWTON_BUILD_TESTS "Build tests" OFF)

find_package(Eigen3 3.4 REQUIRED NO_MODULE)

# Library target
add_library(newton
    src/logbarrier.cpp
)
add_library(newton::newton ALIAS newton)

target_include_directories(newton PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_link_libraries(newton PUBLIC Eigen3::Eigen)
target_compile_features(newton PUBLIC cxx_std_20)

# Executable
add_executable(newton_main src/main.cpp)
target_link_libraries(newton_main PRIVATE newton)

if(NEWTON_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

if(NEWTON_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

include(GNUInstallDirs)

install(TARGETS newton
    EXPORT newtonTargets
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(DIRECTORY include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(EXPORT newtonTargets
    FILE newtonTargets.cmake
    NAMESPACE newton::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/newton
)
