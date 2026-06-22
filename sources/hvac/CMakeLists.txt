cmake_minimum_required(VERSION 3.21)

project(hvac_standalone VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS
    Core Gui Qml Quick QuickControls2 Core5Compat Quick3D ShaderTools
)

qt_add_executable(hvac_standalone
    src/main.cpp
    src/hvacbackend.cpp
    src/hvacbackend.h
    hvac.qrc
    images/images.qrc
)

qt6_add_shaders(hvac_standalone "hvac_shaders"
    PREFIX "/"
    FILES windflow.frag
)

set_target_properties(hvac_standalone PROPERTIES
    QT_ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android"
)

target_link_libraries(hvac_standalone PRIVATE
    Qt6::Core Qt6::Gui Qt6::Qml Qt6::Quick Qt6::QuickControls2
    Qt6::Core5Compat Qt6::Quick3D Qt6::ShaderTools
)
