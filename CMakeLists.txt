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
        Test
        REQUIRED)

qt6_add_resources(resources_vis shaders.qrc)

enable_testing(true)

set(LIBS
        Qt::Core
        Qt::Gui
        Qt::Widgets
        Qt6::OpenGLWidgets)

set(SOURCE
        src/oxidize.h
        src/ui/MainApp.cpp src/ui/MainApp.h src/ui/MainApp.ui src/ui/VolumeWidget.cpp src/ui/VolumeWidget.h src/ui/InstanceSplitter.cpp src/ui/InstanceSplitter.h src/ui/ViewArea.cpp src/ui/ViewArea.h
        src/volume/dat_reader.cpp src/volume/dat_reader.h src/volume/volume.h src/volume/volume.cpp src/volume/VolumeTexture.cpp src/volume/VolumeTexture.h src/volume/GeometryBuffer.cpp src/volume/GeometryBuffer.h src/volume/DataRenderer.cpp src/volume/DataRenderer.h src/volume/renderer.cpp src/volume/renderer_types.h
        src/util/MoveCell.cpp src/util/MoveCell.h
        ${resources_vis})

set(TEST_SOURCE
        test/example_tests.cpp test/example_tests.h)

add_executable(vis_project src/main.cpp ${SOURCE})

add_executable(vis_project_tests
        test/main.cpp
        ${SOURCE}
        ${TEST_SOURCE} )

target_link_libraries(vis_project ${LIBS})
target_link_libraries(vis_project_tests Qt6::Test ${LIBS})

add_test(NAME test_lower COMMAND vis_project_tests -Tlower)
add_test(NAME test_upper COMMAND vis_project_tests -Tupper)
add_test(NAME test_simple COMMAND vis_project_tests -Tmysimpletest)

