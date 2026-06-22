cmake_minimum_required(VERSION 3.21)

project(launcher_standalone VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Qml Quick)

qt_add_executable(launcher_standalone
    src/main.cpp
    qml/qml.qrc
    qml/images/images.qrc
)

target_compile_definitions(launcher_standalone PRIVATE
    AAOS_APP_NAME="NESG Launcher"
)

set_target_properties(launcher_standalone PROPERTIES
    QT_ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android"
)

target_link_libraries(launcher_standalone PRIVATE
    Qt6::Core Qt6::Gui Qt6::Qml Qt6::Quick
)
