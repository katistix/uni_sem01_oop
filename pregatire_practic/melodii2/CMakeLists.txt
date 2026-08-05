cmake_minimum_required(VERSION 4.2)
project(melodii2)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)


find_package(Qt6 COMPONENTS
        Core
        Gui
        Widgets
        REQUIRED)

add_executable(melodii2 main.cpp
        domain/Melodie.cpp
        domain/Melodie.h
        repo/RepoMelodii.cpp
        repo/RepoMelodii.h
        service/ServiceMelodii.cpp
        service/ServiceMelodii.h
        gui/MelodiiTableModel.cpp
        gui/MelodiiTableModel.h
        gui/GUI.cpp
        gui/GUI.h
)
target_link_libraries(melodii2
        Qt::Core
        Qt::Gui
        Qt::Widgets
)

