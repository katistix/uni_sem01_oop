cmake_minimum_required(VERSION 3.16)
project(lab08)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 COMPONENTS Widgets REQUIRED)

add_executable(lab08 main.cpp
        utils/CustomVector.h
        domain/Produs.cpp
        domain/Produs.h
        repo/RepoAbstract.h
        repo/RepoProduse.cpp
        repo/RepoProduse.h
        repo/RepoProduseFile.cpp
        repo/RepoProduseFile.h
        repo/RepoMap.cpp
        repo/RepoMap.h
        service/ServiceProduse.cpp
        service/ServiceProduse.h
        ui/UI.cpp
        ui/UI.h
        ui/GUI.cpp
        ui/GUI.h
        exceptions/RepositoryException.h
        validators/ProdusValidator.cpp
        validators/ProdusValidator.h
        utils/ProdusComparators.h
        repo/CosCumparaturi.cpp
        repo/CosCumparaturi.h)

target_link_libraries(lab08 PRIVATE Qt6::Widgets)

add_executable(tests tests.cpp
        utils/CustomVector.h
        domain/Produs.cpp
        domain/Produs.h
        repo/RepoAbstract.h
        repo/RepoProduse.cpp
        repo/RepoProduse.h
        repo/RepoProduseFile.cpp
        repo/RepoProduseFile.h
        repo/RepoMap.cpp
        repo/RepoMap.h
        service/ServiceProduse.cpp
        service/ServiceProduse.h
        validators/ProdusValidator.cpp
        validators/ProdusValidator.h
        utils/ProdusComparators.h
        repo/CosCumparaturi.cpp
        repo/CosCumparaturi.h
        ui/UI.cpp
        ui/UI.h)
