cmake_minimum_required(VERSION 4.2)
project(simulare_oop)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)


find_package(Qt6 COMPONENTS
        Core
        Gui
        Widgets
        REQUIRED)

add_executable(simulare_oop main.cpp
        domain/Consult.h
        domain/Consult.cpp
        repo/ConRepo.cpp
        repo/ConRepo.h
        service/ConService.cpp
        service/ConService.h
        ui/GUI.cpp
        ui/GUI.h
)
add_executable(teste teste.cpp
        domain/Consult.h
        domain/Consult.cpp
        repo/ConRepo.cpp
        repo/ConRepo.h
        service/ConService.cpp
        service/ConService.h
)
target_link_libraries(simulare_oop
        Qt::Core
        Qt::Gui
        Qt::Widgets
)

