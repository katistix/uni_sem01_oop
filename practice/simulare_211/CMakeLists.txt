cmake_minimum_required(VERSION 4.2)
project(simulare_211)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)


find_package(Qt6 COMPONENTS
        Core
        Gui
        Widgets
        REQUIRED)
add_executable(simulare_211 main.cpp
        domain/Rochie.cpp
        domain/Rochie.h
        repos/RochieRepo.cpp
        repos/RochieRepo.h
        services/Service.cpp
        services/Service.h
        ui/GUI.cpp
        ui/GUI.h)

add_executable(tests tests.cpp
        domain/Rochie.cpp
        domain/Rochie.h
        tests.cpp
        repos/RochieRepo.cpp
        repos/RochieRepo.h
        services/Service.cpp
        services/Service.h)


target_link_libraries(simulare_211 PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
)

