cmake_minimum_required(VERSION 4.2)
project(tractoare)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)


find_package(Qt6 COMPONENTS
        Core
        Gui
        Widgets
        REQUIRED)

add_executable(tractoare main.cpp
        domain/Tractor.cpp
        domain/Tractor.h
        gui/TractorTableModel.h
        gui/GUI.h
        repo/RepoTractoare.cpp
        repo/RepoTractoare.h
        service/ServiceTractoare.cpp
        service/ServiceTractoare.h
        gui/DesenRotiWidget.h)
target_link_libraries(tractoare
        Qt::Core
        Qt::Gui
        Qt::Widgets
)

