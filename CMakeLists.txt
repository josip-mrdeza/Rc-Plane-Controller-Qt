cmake_minimum_required(VERSION 3.16)

project(PlaneController VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(Qt6 CMAKE_PREFIX_PATH "C:/Qt/6.10.3/mingw_64/lib/cmake")
find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(Qt6 REQUIRED COMPONENTS Core Gui Qml Quick QuickWidgets Quick3D SerialPort Network)
include_directories(${CMAKE_CURRENT_SOURCE_DIR})
set(PROJECT_SOURCES
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui

    stats_widget.cpp
    stats_widget.h
    stats_widget.ui
)

qt_add_executable(PlaneController
    MANUAL_FINALIZATION
    ${PROJECT_SOURCES}

    stats_widget.h stats_widget.cpp stats_widget.ui
    map_widget.h map_widget.cpp map_widget.ui
    extra_stats_widget.h extra_stats_widget.cpp extra_stats_widget.ui
    plane_packet.h plane_packet.cpp
    map_menu_widget.h map_menu_widget.cpp map_menu_widget.ui
    helpers.h helpers.cpp
    plane_3d_object.qml
    plane_3d_widget.h plane_3d_widget.cpp plane_3d_widget.ui
    uart_mcu_comms.h uart_mcu_comms.cpp
    tile_fetcher.h tile_fetcher.cpp
    pid_graph_widget.h pid_graph_widget.cpp
    pid_config_widget.h pid_config_widget.cpp pid_config_widget.ui
    battery_graph_widget.h battery_graph_widget.cpp battery_graph_widget.ui
)
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET PlaneController APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation

target_link_libraries(PlaneController PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
target_link_libraries(PlaneController
    PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Qml
    Qt6::Quick
    Qt6::QuickWidgets
    Qt6::Quick3D
    Qt6::SerialPort
    Qt6::Network
)
# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(PlaneController PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS PlaneController
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(PlaneController)
endif()
