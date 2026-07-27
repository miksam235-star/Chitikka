cmake_minimum_required(VERSION 3.10)

project(DataCollection)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)
find_package(dlib REQUIRED)

add_executable(DataCollection
    DataCollection.cpp
)

target_link_libraries(DataCollection
    ${OpenCV_LIBS}
    dlib::dlib
)

target_include_directories(DataCollection PRIVATE
    ${OpenCV_INCLUDE_DIRS}
)