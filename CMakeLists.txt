cmake_minimum_required(VERSION 3.16)
project(qnonogram LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

set(SOURCES
    main.cpp
    mainwindow.cpp
    dimensiondialog.cpp
    settingsdialog.cpp
    gamecontroller.cpp
    puzzlemodel.cpp
    puzzleview.cpp
    nonoengine.cpp
    nonolinesolver.cpp
    nonosolver.cpp
)

set(HEADERS
    defines.h
    mainwindow.h
    dimensiondialog.h
    settingsdialog.h
    gamecontroller.h
    puzzlemodel.h
    puzzleview.h
    nonoengine.h
    nonolinesolver.h
    nonosolver.h
)

qt_add_executable(qnonogram
    ${SOURCES}
    ${HEADERS}
    icons.qrc
)

target_link_libraries(qnonogram PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
)

target_compile_options(qnonogram PRIVATE -Wall -Wextra)

install(TARGETS qnonogram DESTINATION bin)
