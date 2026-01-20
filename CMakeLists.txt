cmake_minimum_required(VERSION 3.16)

set(CMAKE_TOOLCHAIN_FILE "C:/vcpkg/scripts/buildsystems/vcpkg.cmake" CACHE STRING "")

project(DicomViewer
    VERSION 1.0.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(DCMTK REQUIRED)

add_executable(${PROJECT_NAME}
    src/main.cpp

    src/model/DicomModel.cpp
    src/ui/DicomViewer.cpp
    src/ui/DicomOverlayWidget.cpp
    src/ui/ZoomLabel.cpp

    include/model/DicomModel.h
    include/ui/DicomViewer.h
    include/ui/DicomOverlayWidget.h
    include/ui/ZoomLabel.h
)

target_include_directories(${PROJECT_NAME}
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        Qt6::Widgets
        DCMTK::dcmdata
        DCMTK::dcmimgle
        DCMTK::dcmimage
        DCMTK::dcmjpeg
        DCMTK::ofstd
        DCMTK::oflog
)

if(WIN32)
    set_target_properties(${PROJECT_NAME}
        PROPERTIES
            WIN32_EXECUTABLE TRUE
    )
endif()
