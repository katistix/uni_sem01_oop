cmake_minimum_required(VERSION 4.2)
project(examen_practic)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)


find_package(Qt6 COMPONENTS
        Core
        Gui
        Widgets
        REQUIRED)

add_executable(examen_practic main.cpp
        domain/Utilaj.cpp
        domain/Utilaj.h
        repo/RepoUtilaje.cpp
        repo/RepoUtilaje.h
        service/ServiceUtilaje.cpp
        service/ServiceUtilaje.h
        gui/GUI.h
        gui/UtilajTableModel.h
        teste/Teste.cpp
        teste/Teste.h
        gui/DesenWidget.cpp
        gui/DesenWidget.h)


add_executable(tests teste.cpp
        domain/Utilaj.cpp
        domain/Utilaj.h
        repo/RepoUtilaje.cpp
        repo/RepoUtilaje.h
        service/ServiceUtilaje.cpp
        service/ServiceUtilaje.h
        teste/Teste.cpp
        teste/Teste.h
)
target_link_libraries(examen_practic
        Qt::Core
        Qt::Gui
        Qt::Widgets
)

