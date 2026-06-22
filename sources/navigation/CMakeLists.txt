cmake_minimum_required(VERSION 3.21)

project(navigation_standalone VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS
    Core Gui Network Qml Quick QuickControls2 Core5Compat
    Positioning Location WebView WebViewQuick
)

qt_add_executable(navigation_standalone
    src/main.cpp
    src/goongrestclient.cpp
    src/goongrestclient.h
    src/searchcontroller.cpp
    src/searchcontroller.h
    src/navigationbridge.cpp
    src/navigationbridge.h
    src/themebackend.cpp
    src/themebackend.h
    qml/qml.qrc
    qml/images/images.qrc
)

set_target_properties(navigation_standalone PROPERTIES
    QT_ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android"
)

target_link_libraries(navigation_standalone PRIVATE
    Qt6::Core Qt6::Gui Qt6::Network Qt6::Qml Qt6::Quick Qt6::QuickControls2
    Qt6::Core5Compat Qt6::Positioning Qt6::Location Qt6::WebView Qt6::WebViewQuick
)
