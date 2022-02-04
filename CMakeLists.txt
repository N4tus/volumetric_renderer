cmake_minimum_required(VERSION 3.20.2)
project(vis_project)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

set(CMAKE_PREFIX_PATH $ENV{QT_CMAKE_PREFIX_PATH})

find_package(Qt6 COMPONENTS
        Core
        Gui
        Widgets
        OpenGLWidgets
        REQUIRED)

add_executable(vis_project
        src/main.cpp
        src/oxidize.h
        src/ui/MainApp.cpp src/ui/MainApp.h src/ui/MainApp.ui
        src/volume/dat_reader.cpp src/volume/dat_reader.h src/volume/volume.h src/volume/volume.cpp src/volume/VolumeTexture.cpp src/volume/VolumeTexture.h)
target_link_libraries(vis_project
        Qt::Core
        Qt::Gui
        Qt::Widgets
        Qt6::OpenGLWidgets
        )

