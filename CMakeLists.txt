cmake_minimum_required(VERSION 3.16)
project(Chitikka LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

if(NOT OpenCV_DIR)
    set(OpenCV_DIR "C:/OpenCV-MinGW-Build-OpenCV-4.5.5-x64")
endif()

find_package(OpenCV REQUIRED)
add_subdirectory(dlib)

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

add_custom_command(TARGET Chitikka POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory $<TARGET_FILE_DIR:Chitikka>/models
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_SOURCE_DIR}/models/shape_predictor_68_face_landmarks.dat
        $<TARGET_FILE_DIR:Chitikka>/models/shape_predictor_68_face_landmarks.dat
    COMMENT "Copying face landmark model"
)

if(WIN32)
    set(_qt_bin "${Qt6_DIR}/../../../bin")
    get_filename_component(_qt_bin "${_qt_bin}" ABSOLUTE)

    set(_opencv_bin "${OpenCV_DIR}/x64/mingw/bin")
    if(NOT EXISTS "${_opencv_bin}")
        set(_opencv_bin "${OpenCV_DIR}/bin")
    endif()

    add_custom_command(TARGET Chitikka POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${_qt_bin}/Qt6Core.dll"
            "${_qt_bin}/Qt6Gui.dll"
            "${_qt_bin}/Qt6Widgets.dll"
            $<TARGET_FILE_DIR:Chitikka>
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${_qt_bin}/../plugins/platforms"
            $<TARGET_FILE_DIR:Chitikka>/platforms
        COMMENT "Copying Qt runtime"
    )

    if(EXISTS "${_opencv_bin}")
        file(GLOB _opencv_dlls "${_opencv_bin}/libopencv_*.dll")
        foreach(_dll ${_opencv_dlls})
            add_custom_command(TARGET Chitikka POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    "${_dll}"
                    $<TARGET_FILE_DIR:Chitikka>
            )
        endforeach()
    endif()
endif()
