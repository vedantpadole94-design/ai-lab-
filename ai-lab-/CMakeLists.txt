cmake_minimum_required(VERSION 3.15)
project(ai_lab_cpp CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB PROBLEM_DIRS ${CMAKE_SOURCE_DIR}/Problem_*)
list(SORT PROBLEM_DIRS)

foreach(dir ${PROBLEM_DIRS})
    get_filename_component(name ${dir} NAME)
    add_executable(${name} ${dir}/main.cpp)
endforeach()
