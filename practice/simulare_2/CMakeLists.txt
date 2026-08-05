cmake_minimum_required(VERSION 4.2)
project(simulare_2)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 COMPONENTS
        Core
        Gui
        Widgets
        REQUIRED)

add_executable(simulare_2 main.cpp
        domain/Masina.cpp
        domain/Masina.h
        repo/MasinaRepo.cpp
        repo/MasinaRepo.h
        ui/GUI.cpp
        ui/GUI.h
        service/MasinaService.cpp
        service/MasinaService.h
)


add_executable(tests tests.cpp
        domain/Masina.cpp
        domain/Masina.h
        repo/MasinaRepo.cpp
        repo/MasinaRepo.h
        service/MasinaService.cpp
        service/MasinaService.h
)
target_link_libraries(simulare_2
        Qt::Core
        Qt::Gui
        Qt::Widgets
)

