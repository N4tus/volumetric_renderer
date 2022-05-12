cmake_minimum_required(VERSION 3.20.2)
project(vis_project)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

set(CMAKE_PREFIX_PATH $ENV{QT_CMAKE_PREFIX_PATH})

function(addprefix prefix list_name out_list)
    set(TMP_LIST)
    foreach(l ${${list_name}})
        list(APPEND TMP_LIST ${prefix}${l})
    endforeach()
    set(${out_list} ${TMP_LIST} PARENT_SCOPE)
endfunction()

find_package(Qt6 COMPONENTS
        Core
        Gui
        Widgets
        OpenGLWidgets
        Concurrent
        Test
        REQUIRED)

qt6_add_resources(resources_vis shaders.qrc icons.qrc)

enable_testing(true)

set(VOLUME_SRC # src/volume/
        dat_reader.cpp dat_reader.h
        volume.h volume.cpp
        VolumeTexture.cpp VolumeTexture.h
        GeometryBuffer.cpp GeometryBuffer.h
        DataRenderer.cpp DataRenderer.h
        renderer.cpp
        renderer_types.h
        DataRendererStore.cpp DataRendererStore.h
        UpdateDispatcher.cpp UpdateDispatcher.h
        RendererIndex.cpp RendererIndex.h
        property_link.h
        SharedProperties.cpp SharedProperties.h
        LinkToken.cpp LinkToken.h
        property_link_count.h
        geometry_environment.cpp geometry_environment.h
        Fbo.cpp Fbo.h
        ShaderEnvironment.cpp ShaderEnvironment.h
        TransferFunction.cpp TransferFunction.h
        GLTex.cpp GLTex.h
        )

set(UI_SRC # src/ui/
        MainApp.cpp MainApp.h MainApp.ui
        VolumeWidget.cpp VolumeWidget.h
        InstanceSplitter.cpp InstanceSplitter.h
        ViewArea.cpp ViewArea.h
        TransferFnWidget.cpp TransferFnWidget.h
        SideCard.cpp SideCard.h
        VolumeHeader.cpp VolumeHeader.h VolumeHeader.ui
        MainHeaderBar.cpp MainHeaderBar.h MainHeaderBar.ui
        LinkTokenWidget.cpp LinkTokenWidget.h
        FlowLayout.cpp FlowLayout.h
        RenderSettings.cpp RenderSettings.h RenderSettings.ui
        render_settings_event.cpp render_settings_event.h
        LinkTokenDialog.cpp LinkTokenDialog.h
        )

set(IMGUIZMO # vendor/imguizmo/
        GraphEditor.cpp GraphEditor.h
        ImCurveEdit.cpp ImCurveEdit.h
        ImGradient.cpp ImGradient.h
        ImGuizmo.cpp ImGuizmo.h
        ImSequencer.cpp ImSequencer.h
        ImZoomSlider.h
        )

addprefix(src/volume/ VOLUME_SRC _VOLUME_SRC)
addprefix(src/ui/ UI_SRC _UI_SRC)
addprefix(vendor/imguizmo/ IMGUIZMO _IMGUIZMO)

set(SOURCE
        src/oxidize.h
        src/util/MoveCell.cpp src/util/MoveCell.h
        src/util/plane_math.cpp src/util/plane_math.h
        ${_UI_SRC}
        ${_VOLUME_SRC}
        ${_IMGUIZMO}
        ${resources_vis})

set(TEST_SOURCE
        test/example_tests.cpp test/example_tests.h test/UpdateDispatcherTest.cpp test/UpdateDispatcherTest.h
        test/TransferFunctionSamplerTest.cpp test/TransferFunctionSamplerTest.h)

add_executable(vis_project src/main.cpp ${SOURCE})

add_executable(vis_project_tests
        test/main.cpp
        ${SOURCE}
        ${TEST_SOURCE} )

if (WIN32)
    set(CMAKE_SHARED_LIBRARY_PREFIX "")
endif ()

include(CheckIPOSupported)
check_ipo_supported(RESULT supported OUTPUT error)

if(supported)
    message(STATUS "IPO / LTO enabled")
    set_property(TARGET vis_project PROPERTY INTERPROCEDURAL_OPTIMIZATION TRUE)
else()
    message(STATUS "IPO / LTO not supported: <${error}>")
endif()

add_subdirectory(vendor/expected)
target_include_directories(vis_project PRIVATE vendor/expected/include)
target_include_directories(vis_project_tests PRIVATE vendor/expected/include)

add_subdirectory(vendor/qtimgui)
target_include_directories(vis_project PRIVATE vendor/qtimgui/src)
target_include_directories(vis_project_tests PRIVATE vendor/qtimgui/src)
target_include_directories(vis_project PRIVATE vendor/qtimgui/modules/imgui)
target_include_directories(vis_project_tests PRIVATE vendor/qtimgui/modules/imgui)
target_include_directories(vis_project PRIVATE vendor/qtimgui/modules/implot)
target_include_directories(vis_project_tests PRIVATE vendor/qtimgui/modules/implot)

target_include_directories(vis_project PRIVATE vendor/imguizmo)
target_include_directories(vis_project_tests PRIVATE vendor/imguizmo)

add_subdirectory(vendor/range-v3)
target_include_directories(vis_project PRIVATE vendor/range-v3/include)
target_include_directories(vis_project_tests PRIVATE vendor/range-v3/include)

target_compile_options(vis_project PUBLIC -fno-exceptions)


set(LIBS
        Qt::Core
        Qt::Gui
        Qt::Widgets
        Qt6::OpenGLWidgets
        Qt6::Concurrent
        qt_imgui_widgets
        )

target_link_libraries(vis_project ${LIBS})
target_link_libraries(vis_project_tests Qt6::Test ${LIBS})

target_compile_definitions(vis_project PUBLIC PROJECT_DIR="${PROJECT_SOURCE_DIR}")
target_compile_definitions(vis_project_tests PUBLIC PROJECT_DIR="${PROJECT_SOURCE_DIR}")
target_compile_definitions(vis_project_tests PUBLIC Q_TEST)

add_test(NAME test_lower COMMAND vis_project_tests -Tlower)
add_test(NAME test_upper COMMAND vis_project_tests -Tupper)
add_test(NAME test_simple COMMAND vis_project_tests -TSimpleTest)
add_test(NAME update_dispatcher COMMAND vis_project_tests -TUpdateDispatcherTest)
add_test(NAME trans_fn_sampler COMMAND vis_project_tests -TTransferFunctionSamplerTest)

