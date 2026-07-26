cmake_minimum_required(VERSION 3.16)
project(Chitikka LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Qt's uic/moc need these on
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(OpenCV REQUIRED)
find_package(dlib REQUIRED)

add_executable(Chitikka
    main.cpp
    selfiewindow.h
    selfiewindow.cpp
    selfiewindow.ui
    resultswindow.h
    resultswindow.cpp
    resultswindow.ui
    faceanalyzer.h
    faceanalyzer.cpp
)

target_include_directories(Chitikka PRIVATE ${OpenCV_INCLUDE_DIRS})

target_link_libraries(Chitikka PRIVATE
    Qt6::Widgets
    ${OpenCV_LIBS}
    dlib::dlib
)

# Copy the dlib landmark model next to the built exe so the app can find it
# at runtime with the relative path "models/shape_predictor_68_face_landmarks.dat"
add_custom_command(TARGET Chitikka POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory
        $<TARGET_FILE_DIR:Chitikka>/models
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_SOURCE_DIR}/models/shape_predictor_68_face_landmarks.dat
        $<TARGET_FILE_DIR:Chitikka>/models/shape_predictor_68_face_landmarks.dat
)
