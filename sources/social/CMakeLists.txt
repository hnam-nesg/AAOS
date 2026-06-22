cmake_minimum_required(VERSION 3.21)

project(social_standalone VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS
    Core Gui Qml Quick QuickControls2 Core5Compat WebView WebViewQuick
)

qt_add_executable(social_standalone
    src/main.cpp
    src/socialbackend.cpp
    src/socialbackend.h
    src/themebackend.cpp
    src/themebackend.h
    qml.qrc
    images/images.qrc
)

set_target_properties(social_standalone PROPERTIES
    QT_ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android"
)

target_link_libraries(social_standalone PRIVATE
    Qt6::Core Qt6::Gui Qt6::Qml Qt6::Quick Qt6::QuickControls2
    Qt6::Core5Compat Qt6::WebView Qt6::WebViewQuick
)
