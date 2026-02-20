cmake_minimum_required(VERSION 3.16)
project(MSTPrimDemo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
qt_standard_project_setup()

qt_add_executable(mst_prim_demo
    main.cpp
    graphmodel.cpp
    graphmodel.h
    primsolver.cpp
    primsolver.h
    mstdemowindow.cpp
    mstdemowindow.h
)

target_link_libraries(mst_prim_demo PRIVATE Qt6::Widgets)
