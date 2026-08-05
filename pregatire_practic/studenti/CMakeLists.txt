cmake_minimum_required(VERSION 4.2)
project(studenti)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)


find_package(Qt6 COMPONENTS
        Core
        Gui
        Widgets
        REQUIRED)

add_executable(studenti main.cpp
        domain/Student.h
        gui/StudentsTableModel.h
        tests/Tests.cpp
        tests/Tests.h
        gui/GUI.h
        repo/StudentiRepo.cpp
        repo/StudentiRepo.h
        service/StudentiService.cpp
        service/StudentiService.h
)
target_link_libraries(studenti
        Qt::Core
        Qt::Gui
        Qt::Widgets
)

