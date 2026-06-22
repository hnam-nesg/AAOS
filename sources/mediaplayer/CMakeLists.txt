cmake_minimum_required(VERSION 3.21)

project(mediaplayer_standalone VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Qml Quick QuickControls2)

qt_add_executable(mediaplayer_standalone
    src/main.cpp
    src/androidmediabridge.cpp
    src/androidmediabridge.h
    src/mediabackend.cpp
    src/mediabackend.h
    src/mediaqmlbackend.cpp
    src/mediaqmlbackend.h
    qml/qml.qrc
    qml/images/images.qrc
)

set_target_properties(mediaplayer_standalone PROPERTIES
    QT_ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android"
)

target_link_libraries(mediaplayer_standalone PRIVATE
    Qt6::Core Qt6::Gui Qt6::Qml Qt6::Quick Qt6::QuickControls2
)
