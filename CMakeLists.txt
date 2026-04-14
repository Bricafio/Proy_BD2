cmake_minimum_required(VERSION 3.14)
project(DBMS_PROJECT)
cmake_policy(SET CMP0144 NEW)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Python REQUIRED COMPONENTS Interpreter Development)

execute_process(
  COMMAND python -m pybind11 --cmakedir
  OUTPUT_VARIABLE pybind11_DIR
  OUTPUT_STRIP_TRAILING_WHITESPACE
)

set(pybind11_DIR ${pybind11_DIR})

find_package(pybind11 REQUIRED)

add_library(binding_lib INTERFACE)
target_include_directories(binding_lib INTERFACE
  ${CMAKE_SOURCE_DIR}/src/DBMS/structures
)

pybind11_add_module(hnsw
  src/DBMS/structures/module.cpp
)

target_link_libraries(hnsw PRIVATE binding_lib)

install(TARGETS hnsw LIBRARY DESTINATION ${CMAKE_SOURCE_DIR})